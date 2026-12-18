"""Devin custom subagent profiles (.devin/agents): the lane B model ladder is pinned to
exact catalogue model ids, and every worker profile carries the tools the protocol needs."""
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
AGENTS = REPO / ".devin" / "agents"


def frontmatter(path: Path) -> dict[str, object]:
    text = path.read_text()
    assert text.startswith("---\n"), path
    end = text.index("\n---\n", 4)
    out: dict[str, object] = {}
    key = None
    for line in text[4:end].splitlines():
        if line.startswith("  - ") and key:
            if not isinstance(out.get(key), list):
                out[key] = []
            out[key].append(line[4:])
        elif ":" in line:
            key, value = line.split(":", 1)
            value = value.strip()
            if ": " in value and not value.startswith(('"', "'")):
                raise ValueError(f"{path}: YAML plain scalar cannot contain colon-space: {line}")
            out[key] = value
    return out


class DevinAgents(unittest.TestCase):
    def test_lane_b_model_ladder(self):
        models = {p.name: frontmatter(p).get("model") for p in AGENTS.glob("gp4-worker*.md")}
        self.assertEqual(models["gp4-worker.md"], "swe")                      # free first pass
        self.assertEqual(models["gp4-worker-max.md"], "swe-2-1-max")          # free highest reasoning
        self.assertEqual(models["gp4-worker-big.md"], "opus")                 # Claude frontier arm
        self.assertEqual(models["gp4-worker-big-gpt.md"], "gpt-5-6-sol-max")  # GPT frontier arm

    def test_worker_profiles_have_write_tools_and_one_line_prompt_contract(self):
        for name in ("gp4-worker", "gp4-worker-max", "gp4-worker-big", "gp4-worker-big-gpt"):
            path = AGENTS / f"{name}.md"
            fm = frontmatter(path)
            self.assertEqual(fm.get("name"), name)
            self.assertIn("ID=<id> FILTERS=", fm.get("description", ""))
            self.assertIn("COUNT=", fm.get("description", ""))
            self.assertIn("CAP=", fm.get("description", ""))
            for tool in ("read", "write", "edit", "exec"):
                self.assertIn(tool, fm.get("allowed-tools", []), f"{name}: {tool}")
            body = path.read_text().split("\n---\n", 1)[1]
            self.assertIn("`.claude/agents/gp4-worker.md`", body)
            self.assertIn("GP4RE_AGENT=<ID> .venv/Scripts/python.exe -m gp4re work", body)


if __name__ == "__main__":
    unittest.main()
