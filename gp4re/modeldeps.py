"""Dependency slicing for the oracle's import and COM models.

The regress fingerprint needs to know which source slice of stubs.py, or of its mixin
winstubs.py, implements one modelled import. This module parses Python source without importing it, follows the
plain self.method/module-function references a model makes, and hashes that closure.
Unparseable or dynamic input falls back to the whole file: extra re-verification is
safe, a missed dependency is not.
"""
from __future__ import annotations

import ast
import hashlib
from collections import deque

MIXINS = {"WindowStubs": "ImportStubs"}      # the methods of a mixin are found through self like the class's own
WIN_STATE = {"win_rng", "win_origin", "win_cursor", "win_error_mode", "messages"}


def stub_source(read_text) -> str:
    """The import models as one text: stubs.py and its mixin. read_text(name) gives a module's source."""
    return read_text("stubs.py") + "\n" + read_text("winstubs.py")


class PySlice:
    """Static source-object dependency index for one Python module."""

    def __init__(self, text: str):
        self.text = text
        self.tree = ast.parse(text)
        self.nodes: dict[str, ast.AST] = {}
        self.class_of: dict[str, str] = {}
        for node in self.tree.body:
            if isinstance(node, (ast.FunctionDef, ast.AsyncFunctionDef)):
                self.nodes[node.name] = node
            elif isinstance(node, ast.ClassDef):
                self.nodes[node.name] = node
                for sub in node.body:
                    if isinstance(sub, (ast.FunctionDef, ast.AsyncFunctionDef)):
                        owner = MIXINS.get(node.name, node.name)
                        qname = f"{owner}.{sub.name}"
                        self.nodes[qname] = sub
                        self.class_of[qname] = owner
            elif isinstance(node, (ast.Assign, ast.AnnAssign)):
                targets = node.targets if isinstance(node, ast.Assign) else [node.target]
                for target in targets:
                    if isinstance(target, ast.Name):
                        self.nodes.setdefault(target.id, node)

    def refs(self, name: str) -> tuple[set[str], set[str]]:
        node = self.nodes[name]
        cls = self.class_of.get(name)
        out, attrs = set(), set()
        for sub in ast.walk(node):
            if isinstance(sub, ast.Name) and sub.id in self.nodes:
                out.add(sub.id)
            elif isinstance(sub, ast.Attribute) and isinstance(sub.value, ast.Name) and sub.value.id == "self":
                attrs.add(sub.attr)
                if cls:
                    qname = f"{cls}.{sub.attr}"
                    if qname in self.nodes:
                        out.add(qname)
        out.discard(name)
        return out, attrs

    def closure(self, seeds: list[str]) -> tuple[set[str], set[str]]:
        objs, attrs, todo = set(), set(), [s for s in seeds if s in self.nodes]
        while todo:
            name = todo.pop()
            if name in objs:
                continue
            objs.add(name)
            refs, uses = self.refs(name)
            attrs |= uses
            todo.extend(r for r in refs if r not in objs)
        return objs, attrs

    def segment(self, node: ast.AST) -> str:
        return ast.get_source_segment(self.text, node) or ast.dump(node, annotate_fields=False)

    def dynamic(self, node: ast.AST) -> bool:
        for sub in ast.walk(node):
            if not isinstance(sub, ast.Call):
                continue
            if isinstance(sub.func, ast.Name) and sub.func.id in ("eval", "exec"):
                return True
            if isinstance(sub.func, ast.Name) and sub.func.id == "getattr" and len(sub.args) >= 2 \
                    and not isinstance(sub.args[1], ast.Constant):
                return True
        return False

    def hash_slice(self, seeds: list[str], extra_nodes: list[str] | None = None,
                   extra_text: str = "") -> str:
        objs, attrs = self.closure(seeds)
        if attrs & {"wall_ms", "wall_rng", "wall_live"} and "ImportStubs._wall_reset" in self.nodes:
            more, _ = self.closure(["ImportStubs._wall_reset"])
            objs |= more
        if attrs & WIN_STATE and "ImportStubs._win_reset" in self.nodes:
            more, _ = self.closure(["ImportStubs._win_reset"])
            objs |= more
        if "ImportStubs.start_callback_enum" in objs and "ImportStubs.continue_callback" in self.nodes:
            more, _ = self.closure(["ImportStubs.continue_callback"])
            objs |= more
        extras = {name for name in (extra_nodes or []) if name in self.nodes}
        if any(self.dynamic(self.nodes[name]) for name in objs | extras):
            return hashlib.sha1(self.text.encode()).hexdigest()
        h = hashlib.sha1()
        for name in sorted(objs):
            h.update(name.encode() + b"\0" + self.segment(self.nodes[name]).encode() + b"\0")
        for name in sorted(extras):
            h.update(b"shared\0" + name.encode() + b"\0" + self.segment(self.nodes[name]).encode() + b"\0")
        if extra_text:
            h.update(b"entry\0" + extra_text.encode())
        return h.hexdigest()


def _stub_entries(tree: ast.Module, text: str, table: str = "STUBS") -> dict[str, tuple[str | None, str]] | None:
    for node in tree.body:
        if not isinstance(node, ast.Assign) or not any(isinstance(t, ast.Name) and t.id == table for t in node.targets):
            continue
        if not isinstance(node.value, ast.Dict):
            return None
        out = {}
        for key, value in zip(node.value.keys, node.value.values):
            if key is None and isinstance(value, ast.Name) and value.id != table:      # **WINDOW_STUBS
                more = _stub_entries(tree, text, value.id)
                if more is None:
                    return None
                out.update(more)
                continue
            if not isinstance(key, ast.Constant) or not isinstance(key.value, str):
                return None
            method = None
            if isinstance(value, ast.Tuple) and len(value.elts) >= 2:
                target = value.elts[1]
                if isinstance(target, ast.Attribute) and isinstance(target.value, ast.Name) \
                        and target.value.id in ("ImportStubs", "W"):
                    method = f"ImportStubs.{target.attr}"
            ktxt = ast.get_source_segment(text, key) or repr(key.value)
            vtxt = ast.get_source_segment(text, value) or ast.dump(value, annotate_fields=False)
            out[key.value] = (method, ktxt + ":" + vtxt)
        return out
    return None


class StubModels:
    """Per-import source hashes for one text of the import models (stub_source)."""

    COMMON = ("ImportStubs.__init__", "ImportStubs.reset", "ImportStubs.handles", "ImportStubs.call")
    COM_SUPPORT = (
        "ImportStubs._norm", "ImportStubs._write", "ImportStubs._next_block",
        "ImportStubs._alloc", "ImportStubs._alloc_bytes", "ImportStubs._alloc_cstr",
        "ImportStubs.start_callback_enum", "ImportStubs._dispatch_next_callback",
        "ImportStubs.continue_callback", "ImportStubs._pinned", "ImportStubs._pick",
    )

    def __init__(self, text: str):
        self.text = text
        self.whole = hashlib.sha1(text.encode()).hexdigest()
        self.units: dict[str, str] = {}
        self.wildcard = bool(text)
        self.com_support = self.whole
        if not text:
            self.wildcard = False
            self.com_support = ""
            return
        try:
            deps = PySlice(text)
            entries = _stub_entries(deps.tree, text)
        except (SyntaxError, ValueError):
            return
        if not entries:
            return
        common = [name for name in self.COMMON if name in deps.nodes]
        for imp, (method, entry) in entries.items():
            if method in deps.nodes:
                self.units[imp] = deps.hash_slice([method], common, entry)
            else:
                self.units[imp] = self.whole
        support = [name for name in self.COM_SUPPORT if name in deps.nodes]
        if support:
            shared = [n for n in ("ImportStubs.__init__", "ImportStubs.reset") if n in deps.nodes]
            self.com_support = deps.hash_slice(support, shared)
        self.wildcard = False

    def unit_for(self, imp: str) -> str | None:
        if imp in self.units:
            return self.units[imp]
        return self.whole if self.wildcard else None


def import_reachability(adjacency: dict[int, set[int]], direct: dict[int, set[str]]) -> dict[int, frozenset]:
    """Transitive imports reachable by following directed call edges, SCC-safe."""
    nodes = set(direct) | set(adjacency)
    for dsts in adjacency.values():
        nodes |= dsts
    indices, low, stack, on_stack, comps = {}, {}, [], set(), []
    index = 0
    for start in sorted(nodes):
        if start in indices:
            continue
        indices[start] = low[start] = index
        index += 1
        stack.append(start)
        on_stack.add(start)
        work = [(start, iter(adjacency.get(start, ())))]
        while work:
            node, it = work[-1]
            try:
                nxt = next(it)
            except StopIteration:
                work.pop()
                if work:
                    parent = work[-1][0]
                    low[parent] = min(low[parent], low[node])
                if low[node] == indices[node]:
                    comp = []
                    while True:
                        done = stack.pop()
                        on_stack.remove(done)
                        comp.append(done)
                        if done == node:
                            break
                    comps.append(comp)
                continue
            if nxt not in indices:
                indices[nxt] = low[nxt] = index
                index += 1
                stack.append(nxt)
                on_stack.add(nxt)
                work.append((nxt, iter(adjacency.get(nxt, ()))))
            elif nxt in on_stack:
                low[node] = min(low[node], indices[nxt])

    comp_of = {node: i for i, comp in enumerate(comps) for node in comp}
    dag = [set() for _ in comps]
    own = [set() for _ in comps]
    for node, i in comp_of.items():
        own[i] |= direct.get(node, set())
        for dst in adjacency.get(node, ()):
            j = comp_of[dst]
            if i != j:
                dag[i].add(j)
    indegree = [0] * len(comps)
    for outs in dag:
        for dst in outs:
            indegree[dst] += 1
    q = deque(i for i, n in enumerate(indegree) if n == 0)
    order = []
    while q:
        node = q.popleft()
        order.append(node)
        for dst in dag[node]:
            indegree[dst] -= 1
            if indegree[dst] == 0:
                q.append(dst)
    reach = [set(v) for v in own]
    for node in reversed(order):
        for dst in dag[node]:
            reach[node] |= reach[dst]
    return {node: frozenset(reach[i]) for node, i in comp_of.items()}
