// gp4 lane B fence for OpenCode workers (tools/laneb_driver.py --backend opencode|auto).
//
// The same fence as the Devin pool (.devin/hooks.v1.json) and the Claude workers: every bash, write and edit
// call goes through tools/hooks/guard.py, which refuses writes outside build/scratch/, lead-only gp4re
// commands, git changes, network access and inline scripts. Exit 2 from the guard blocks the call; any other
// failure blocks it too (fail closed). Tools a worker does not need (task, webfetch, patch, ...) are refused.
//
// It is active only in processes the driver starts: GP4RE_AGENT=oc### or GP4_FENCE=1. Opening this repo in the
// OpenCode desktop app for your own work is not fenced. The driver's fence check proves at start that this
// plugin loads under `opencode run`; if it ever fails, see docs/WORKLOAD.md section 8.
import { spawnSync } from "node:child_process";
import { existsSync } from "node:fs";
import path from "node:path";

const ALLOWED = new Set(["read", "list", "glob", "grep", "bash", "write", "edit", "todowrite", "todoread"]);
const AS_CLAUDE = { bash: "Bash", write: "Write", edit: "Edit" };

export const Gp4Guard = async ({ directory, worktree }) => {
  const agent = process.env.GP4RE_AGENT || "";
  if (!/^oc\d+$/.test(agent) && process.env.GP4_FENCE !== "1") return {};
  const root = worktree || directory;
  const guard = path.join(root, "tools", "hooks", "guard.py");
  const venv = process.platform === "win32"
    ? path.join(root, ".venv", "Scripts", "python.exe")
    : path.join(root, ".venv", "bin", "python");
  const py = existsSync(venv) ? venv : process.platform === "win32" ? "python" : "python3";

  return {
    "tool.execute.before": async (input, output) => {
      const tool = input.tool;
      if (!ALLOWED.has(tool)) {
        throw new Error(`Blocked by the gp4 worker fence: the ${tool} tool is not used by lane B workers`);
      }
      const name = AS_CLAUDE[tool];
      if (!name) return;
      if (!existsSync(guard)) throw new Error(`Blocked by the gp4 worker fence: ${guard} not found`);
      const a = (output && output.args) || {};
      const toolInput = name === "Bash"
        ? { command: a.command || "", ...(a.workdir ? { workdir: a.workdir } : {}) }
        : { file_path: a.filePath || a.file_path || a.path || "" };
      const r = spawnSync(py, [guard], {
        cwd: root,
        input: JSON.stringify({ tool_name: name, tool_input: toolInput, cwd: root }),
        env: { ...process.env, CLAUDE_PROJECT_DIR: root },
        encoding: "utf-8",
        timeout: 30000,
      });
      if (r.error || r.status !== 0) {
        throw new Error((r.stderr || String(r.error || `gp4 guard exited ${r.status}`)).trim());
      }
    },
  };
};
