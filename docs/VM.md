# The rented machine (lane B, second machine)

Set up 2026-12-22 at the owner's request: a Windows machine on the owner's Azure for Students credit ($100) that runs
lane B with Claude Sonnet workers alone, while the PC keeps its own driver and its nightly regress. This page is
everything the agent that looks after it needs.

## How it fits together

- **One ledger decides: the PC's.** A batch is claimed there by `vm1` until 2027-01-04 (563 functions on 2026-12-22, 463
  more on 2026-12-23; both are finished). These claims are deliberate: never release or requeue them by hand.
- The machine works on a copy of the ledger in which only those functions are open. The PC never hands them out.
- Its accepts come back as candidates. The PC runs every gate again (`work try --accept`, agents `vm1-cc###`) before
  `src/` changes. One that fails there goes back to the PC's queue. Deferrals come with their tries.
- It has no captures (10 GB), so it only gets functions without captured or derived entry states: the gates replay
  nothing for those, on either machine. On 2026-12-23 that left out only 32 of 649 open functions, so the captures are
  not worth sending (the upload takes about 50 minutes).
- It has no GitHub access and pushes nothing.

## Everyday work

Run these on the PC, from the worktree `..\ogp4-vm` or any checkout that has `tools/lane_split.py`. Devin sessions must
be opened in a worktree: in the main checkout its fence refuses them. The tool finds the main checkout by itself.

```
# bring results home: twice a day, about 50 s per accept
python tools/lane_split.py pull
# how many functions it still has
python tools/lane_split.py status
# what the driver is doing
ssh ogp4-worker 'Get-Content (dir C:/ogp4/build/laneb/driver-*.log | sort LastWriteTime | select -Last 1).FullName -Tail 20'
# Claude's limits (utilization: 1 = used up)
ssh ogp4-worker 'Select-String -Path C:/ogp4/build/laneb/logs/cc*.log -Pattern rate_limit_event | sort {(Get-Item $_.Path).LastWriteTime} | select -Last 1 -Expand Line'
# stop the driver; running workers finish first
ssh ogp4-worker 'New-Item -Force C:/ogp4/state/STOP'
# start it
ssh ogp4-worker 'Remove-Item C:/ogp4/state/STOP -ErrorAction SilentlyContinue; Start-ScheduledTask ogp4-driver'
```

(Git Bash quoting; `ssh` may print a warning about post-quantum key exchange, which is harmless.)

`pull` can be repeated safely. It stops by itself at `state/INGAME` or `build/nightly/RUNNING`; run
`python tools/lane_split.py adopt` when they are gone. The accepted files are left uncommitted under `src/gp4/` in the
main checkout, like every lane B accept; the lead commits them at checkpoints.

## Money

About $0.40 an hour while it runs, disk and address included: about 10 days of the $100 without a break. The subscription's
spending limit is on. Stopping the driver does not stop the cost; only deallocating does (then about $8 a month
for the disk and the address):

```
az vm deallocate -g rg-ogp4-worker -n ogp4-worker --subscription "Azure for Students"
az vm start      -g rg-ogp4-worker -n ogp4-worker --subscription "Azure for Students"
```

The driver starts with the machine, unless `state/STOP` is still there. **Always pass `--subscription "Azure for Students"`.** The
owner's login can also see their university's subscription: never create or change anything there.

## When it is worth running

Both machines use one Claude plan, and the plan is the ceiling, not the computers. Measured on 2026-12-22:

- the PC's five Claude workers alone moved the 5-hour limit from 25% to 56% in 15 minutes, so either machine can use up
  a 5-hour window in about an hour (the owner's own Claude sessions draw on it too);
- 72% of a 5-hour window was 5% of the weekly limit, so a week holds about 14 full windows of its 33.

So the second machine does not make Claude faster. It makes sure no window is missed while the PC is off, in a game,
paused, or in its nightly regress. That matters while the weekly limit has more left than the remaining windows can use:

| Period (UTC) | Run it? |
|---|---|
| until the weekly reset, 24 December 15:00 | yes: about 9 windows left, 95% of the week unused |
| 24 December 15:00 to 31 December 15:00 | until `seven_day` nears 1, then deallocate |
| 31 December 15:00 to the end of the double usage (3 January) | yes: every window counts again |

After 3 January: `pull`, `release`, then ask the owner whether to delete the machine.

## Things that go wrong

- **Fence check failed.** Never skip it. Claude Code runs a project's hooks only in a trusted folder; if the login or
  the folder was recreated, run `.venv\Scripts\python.exe tools\vm\trust_repo.py` there and start again. This
  happened on the first start: the check stopped the driver before any worker launched.
- **ssh times out.** Port 22 is open only to the home address, which the provider can change. Update the rule:
  `az network nsg rule update -g rg-ogp4-worker --nsg-name ogp4-worker-nsg -n ssh-home --source-address-prefixes <address>/32 --subscription "Azure for Students"`.
  Never open it to everyone.
- **Claude is signed out.** Only the owner signs in, in their own window:
  `ssh -t ogp4-worker "powershell -File C:/setup/claude-auth.ps1 login"`. Never ask for a code or a key in chat.
- **Paid credits.** The driver stops a worker that would run on them. Leave that as it is.

## A new batch (first done on 2026-12-23)

When few functions are left, or when changed gates or headers should reach the machine: stop the driver and wait for
"pool empty, exiting" in its log, then on the PC

```
python tools/lane_split.py pull
python tools/lane_split.py reserve --until 2027-01-04T00:00 --leave-every 4
python tools/lane_split.py snapshot
git bundle create ../opengrandprix4/build/vm/repo.bundle <branch>
```

(Both files are in `build/vm` of the main checkout; a path given to `snapshot` is relative to where you run it.) Copy both files to `C:/setup/`, replace `C:\ogp4\state\gp4re.sqlite` with the new
copy, fetch the bundle into `C:\ogp4`, and start the driver. Always `pull` before replacing the ledger copy: results not
fetched by then are lost. 747 functions were left to the PC; those a capture reaches are not offered to the machine.

## Rebuilding it

Azure size `Standard_D4as_v4` (4 cores, 16 GB) in `belgiumcentral`, Windows Server 2025, 64 GB disk. In this student
subscription most sizes and regions are closed; this one works. Then `tools/vm/install.ps1` (Python 3.12.10, Git, MSVC 14.44, Claude
Code 2.1.355), `setup-repo.ps1`, `trust_repo.py`, the owner's sign-in, `register-task.ps1` (Windows password on
standard input), and `claude-auth.ps1` copied to `C:/setup/`. The ssh key, its host entry and that password are in the owner's `.ssh` folder on the PC. Never copy
`state/msvc_env.json` to it: it holds tokens of the session that wrote it, and the machine makes its own.

Check of the machine: 59 of 59 accepted functions passed there as on the PC (3 minutes, 4 at a time); a sixtieth needs a capture.
The first build compiles the whole set and takes about 8 minutes.
