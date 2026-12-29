# Crow CI

Checks for [Crow CI](https://ci.openrac.dev). The agent setup is the same as OpenRAC's (its
`.crow/README.md`). Each workflow runs `.crow/scripts/ci.sh <job>` on a Linux x86_64 agent
(docker or podman). `checks` and `build` run once per merge queue batch, not on every pull request push; `progress`
runs on pull requests too, merged into their target branch. All four decomp
repositories (rac1-decomp to rac4-decomp) use the same workflows, scripts and progress branch.

| Workflow | Runs on | What it does |
|---|---|---|
| `checks` | `queue/master`, by hand | Unit tests, catalogues and sources, return types, the tools compile |
| `progress` | pull requests, `queue/master`, by hand | The committed progress reports are current, agree and pass objdiff |
| `build` | `queue/master`, by hand | The game built from the agent's discs matches them, and so do the reports |
| `port` | `queue/master`, by hand | [OpenRAC](https://git.openrac.dev/OpenRAC/OpenRAC), the port, still reads the C ([below](#openrac)) |
| `publish` | push to `master` | `progress`, then the reports go to the `progress` branch |

`queue/master` is the merge queue's branch ([merge-queue](https://git.openrac.dev/OpenRAC/merge-queue)).

The log shows one line per step and a short result. A long tool's output goes to
`.crow-out/<name>.log`; when it fails, its last 100 lines are shown. A failed job ends with the
command, the line, and the free disk and memory.

## Scripts

| File | What it is |
|---|---|
| `scripts/ci.sh` | The jobs. Only this file differs between the decomp repositories. |
| `scripts/lib.sh` | Log, cache, pixi, pull request merge, report checks and publish. The same everywhere. |
| `scripts/reports.py` | The reports' index (`reports.json`) and the progress summary. The same everywhere. |
| `scripts/discs.py` | Finds a disc image and checks its SHA-256. The same everywhere. |

## OpenRAC

`port` clones OpenRAC and has its translator read every version of the game from the changed C, without
a disc. It fails when the change breaks one, for example with a renamed struct that OpenRAC's own code
uses. What failed before the change too is only a warning.

When OpenRAC has to change as well, push that change to a branch of OpenRAC and name it in a commit
message of the pull request here, on a line of its own:

```
OpenRAC-branch: <branch>
```

`port` then uses that branch, or `develop` once the branch is merged and gone. Merge here first, then the
OpenRAC branch with the new pin. To run it by hand, in OpenRAC:
`python3 tools/decomp_check.py rac2/decomp --source <this checkout> --base <commit before>`.

## Tools

`checks`, `progress` and `publish` run in a plain Ubuntu container. Every tool comes from
[`pixi.toml`](../pixi.toml) at the versions [`pixi.lock`](../pixi.lock) pins: Python, Clang (its MIPS front end parses `src/`), git and rabbitizer.
pixi itself and objdiff's command-line tool are downloaded at fixed versions and checked by
SHA-256. To change a version, edit `pixi.toml`, run `pixi lock` and commit both files.

`build` runs in 32-bit Debian (`i386/debian`, a fixed digest) with Wine and a 32-bit `gcc`, as
`tools/docker/Dockerfile` has them; conda-forge has neither.

The Debian packages (`ci.sh`, `debian_packages`) come from snapshot.debian.org at the date in
`lib.sh` (`debian_snapshot`), so every run gets the same ones. The .deb files and the Python
environment stay in the cache. pixi has nothing 32-bit, so this step does not use it.

## Discs

`build` runs only on an agent labelled `discs-rac2=yes` (in its `CROW_AGENT_LABELS`), and fails
when that agent has no good image, so a pass always means the discs were checked. `checks` and
`progress` never need a disc. To build, put the images on the agent, one name each, as in OpenRAC's
CI, and give it the label:

| File | Release |
|---|---|
| `rac2-ntsc.iso` | USA v1.01 (`SCUS_972.68`) |
| `rac2-ntsc2.iso` | USA v2.00 (`SCUS_972.68`) |
| `rac2-pal.iso` | Europe/Australia (`SCES_516.07`) |
| `rac2-jp.iso` | Japan (`SCPS_150.56`) |
| `rac2-kr.iso` | Korea (`SCKA_200.11`) |

The job looks in `OPENRAC_DISCS` (folders, `:` between them), then in `discs` beside the cache
folder (`/ci-cache/discs` in containers). An image counts only when its SHA-256 is the one in
`scripts/ci.sh`; the hash is read once per copy. A release without a good image is not built,
and the log says why.

For each disc it dumps the programs, builds them with `tools/build.py all --strict`, makes the
report again, and fails when `config/` or `progress/` then differ from what is committed. SN
ProDG's tools come from the public mirrors in docs/build/building.md, checked by SHA-256.

Nothing from a disc leaves the agent: the build stays in the workspace, what it keeps for the
next runs stays in the agent's cache folder (Caches), and nothing is uploaded. Pull request code
runs on the agent and can read its disc folder, so keep Crow's approval for fork pull requests
on.

## Caches

pixi's environment, objdiff and the build's tools stay on the agent, in the folder OpenRAC uses:
`/ci-cache` in containers (the owner mounts a host folder there), `/var/cache/openrac-ci` or
`~/.cache/openrac-ci` on a local agent, in a `rac2-decomp` folder. Without one, each run starts
from nothing. Every download is checked again at each use. Pull requests only read the built compilers; other runs save them.
The compiler source stays there too. It is `gnu-ee-binutils-gcc-1.1.tar.gz` from the
[ps2dev project](http://ps2dev.sourceforge.net/) (GNU GPL), saved by the Web Archive. The archive sometimes refuses
downloads (HTTP 429), so CI takes OpenRAC's unchanged copy first, a
[package on git.openrac.dev](https://git.openrac.dev/OpenRAC/-/packages/generic/gnu-ee-binutils-gcc/1.1) whose
`SOURCE.txt` names the source.

The build keeps what the next run can reuse in the same folder, under `kept/` (lib.sh, `kept`):
the objects of SN's assembler (`RAC2_ASM_CACHE`, tools/build.py) and the C objects
(`build/obj/`), each under a key of everything that makes it, so a run assembles and compiles
again only what its changes reach. What no run has used for three days goes.

## Progress branch

`publish` puts the reports on the `progress` branch, one commit per change, as Lombyte does.
ByteMatch reads them there. Only master's newest commit publishes. A pull request's log shows
its change against its target branch.

`reports.json` on that branch lists every version: its ByteMatch id, its objdiff report and, if
there is one, its functional C list. ByteMatch reads it the same way in every decomp repository.
`default` is the version ByteMatch shows first.

| Version | Report | Made by |
|---|---|---|
| `SCUS_972.68` | `report.json` | the default; `progress/report.json` |
| `SCES_516.07` | `pal/report.json` | `progress/pal/` |
| `SCUS_972.68_v2` | `us2/report.json` | `progress/us2/` |
| `SCPS_150.56` | `jp/report.json` | `progress/jp/` |
| `SCKA_200.11` | `kr/report.json` | `progress/kr/` |

The token is `FORGEJO_REPO_TOKEN`: the `openrac-ci` bot's Forgejo token, from the OpenRAC
organization secret `forgejo_repo_token` in Crow (events push, tag, cron, manual; never pull
requests), the same in every OpenRAC repository. The bot needs write access here. Only
`publish` names it, and the repository does not need to be trusted in Crow. The token reaches
git only for the push, never the tools the job runs, its command line or the log.

`.github/workflows/docker-publish.yml` still publishes the build image to ghcr.io on GitHub.
