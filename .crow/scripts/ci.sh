#!/usr/bin/env bash
# The jobs of Crow CI (.crow/*.yaml), one per workflow:
#
#   .crow/scripts/ci.sh checks     tests, catalogues and sources, return types, tools compile
#   .crow/scripts/ci.sh progress   the committed progress reports are current and valid
#   .crow/scripts/ci.sh publish    progress, then the reports go to the progress branch
#   .crow/scripts/ci.sh build      the game built from the agent's discs (none: it fails)
#   .crow/scripts/ci.sh port       OpenRAC, the port, still reads this C (no disc)
#
# A pull request is checked as it will land: merged into its target. checks, progress and
# publish take their tools from pixi (lib.sh); build has them in its image.
set -euo pipefail

job=${1:?usage: ci.sh checks|progress|publish|build|port}

# --- this repository ---

ci_name=rac2-decomp
base_branch=master

# shellcheck source=.crow/scripts/lib.sh
. "$(dirname "${BASH_SOURCE[0]}")/lib.sh"

# The releases (docs/build/versions.md), in tools/progress.py's names; us is the default.
versions=(us pal us2 jp kr)
# Each release's disc image on the agent and its SHA-256 (docs/build/versions.md).
declare -A discs=(
    [us]="rac2-ntsc.iso 9db2e33e276133cc283647fa3279b37911955e123d6199d10065547eaa9b1ce5"
    [pal]="rac2-pal.iso 519f9fa78b8e821b6bb7fa501fc10e8b10f378e27a6410f68d0dd8952860b41a"
    [us2]="rac2-ntsc2.iso eda31b4519d16014164090e8a36733af63ef8e458a96d37d6054b65c00ec6e72"
    [jp]="rac2-jp.iso cd27f7445fbbc64f8d04f1e92a88c687b7ee84cdfd78d096c600616cb1aa78f5"
    [kr]="rac2-kr.iso aa2234cb4b5d989c334ddccc65be1c712ca48e48d6d804ed1925bbd7db671f78"
)

# --- checks ---

job_checks() {
    say "Unit tests"
    # -b shows a test's output only when it fails.
    python3 -m unittest discover -b -q -s tests
    say "Catalogues and sources"
    python3 tests/check_repository.py
    say "Return types agree across files"
    python3 tests/check_return_types.py --jobs "$(nproc)"
    say "Tools compile"
    python3 - << 'PY'
import py_compile
from pathlib import Path
files = sorted({*Path("tools").glob("*.py"), *Path("tools/compiler").rglob("*.py")})
for f in files:
    py_compile.compile(str(f), doraise=True)
print(f"{len(files)} files compile")
PY
}

# --- progress ---

# The reports as the progress branch holds them: progress/'s layout, by ByteMatch's version ids.
stage_reports() {
    rm -rf "$reports"
    mkdir -p "$reports"
    (cd progress && find . -name report.json -exec cp --parents {} "$reports" \;)
    python3 .crow/scripts/reports.py index "$reports" SCUS_972.68 \
        SCUS_972.68=report.json SCES_516.07=pal/report.json SCUS_972.68_v2=us2/report.json \
        SCPS_150.56=jp/report.json SCKA_200.11=kr/report.json
}

# The committed reports (progress/, tools/progress.py). CI does not make them: that needs a
# build, which needs the discs. It checks that they are current and valid.
job_progress() {
    local version
    # Each fails if C was added to src/ or removed from it without making the reports again, or
    # if two releases' reports disagree on a function they share.
    say "The committed reports are current and agree"
    for version in "${versions[@]}"; do
        python3 tools/progress.py --check --version "$version"
    done
    stage_reports
    check_reports
}

# --- build ---

# The build step's Debian packages and Python requirements (lib.sh, setup_debian).
debian_packages=(ca-certificates curl git make patch xz-utils gcc g++ python3 python3-venv python3-dev wine libc6-dev flex m4 texinfo)
debian_requirements=requirements.txt

# SN ProDG's assembler and linker (docs/build/building.md): public mirrors, each file checked.
sn_as_url=https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_2.0/releases/download/1/eegcc_sn_v2.73a.tar.gz
sn_as_sha256=c839dd63facabe7b76573c114056be61eaa7b3aa2329dd546930ab8f98898c76
sn_ld_url=https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01/releases/download/1/eegcc_2.95.3_sn_v1.36.tar.gz
sn_ld_sha256=80f3724a63ce3c77c8b00d075f5c49448636518700ae251e5d6a6c809bbf5f48

# One SN tool, NAME, from FILE in the archive at URL, kept in the cache. Checked by SHA-256 at
# every use, then copied to toolchain/.
sn_tool() {
    local name=$1 url=$2 file=$3 sha256=$4 dir=$cache/sn-tools got
    mkdir -p "$dir" toolchain/sn-prodg-2.0/ee/bin
    if [ ! -f "$dir/$name" ] || [ "$(sha256sum "$dir/$name" | cut -d' ' -f1)" != "$sha256" ]; then
        retry curl -sSfL --connect-timeout 20 -o "$dir/$name.tar.gz" "$url"
        tar -xzf "$dir/$name.tar.gz" -O "$file" > "$dir/$name.part"
        rm "$dir/$name.tar.gz"
        got=$(sha256sum "$dir/$name.part" | cut -d' ' -f1)
        [ "$got" = "$sha256" ] || { echo "$url $file: the SHA-256 is $got, not $sha256" >&2; exit 1; }
        mv "$dir/$name.part" "$dir/$name"
    fi
    cp "$dir/$name" toolchain/sn-prodg-2.0/ee/bin/
    echo "$name: SHA-256 checked"
}

# The compiler source is the ps2dev project's gnu-ee-binutils-gcc-1.1.tar.gz (GPL), which build.sh
# takes from the Web Archive. The archive refuses downloads when it got many (HTTP 429), so CI uses
# OpenRAC's unchanged copy first (SOURCE.txt beside it names the source) and keeps the file in the
# cache. The SHA-256 is the one in build.sh, which checks the file again.
compiler_source() {
    local file=gnu-ee-binutils-gcc-1.1.tar.gz dir=$cache/compiler-source build=tools/compiler/build.sh
    local copy=https://git.openrac.dev/api/packages/OpenRAC/generic/gnu-ee-binutils-gcc/1.1/$file
    local part=$dir/$file.part.$$ archive sha256 url
    archive=$(grep -o "https://web.archive.org/[^\"]*/$file" "$build")
    sha256=$(sed -n "s/^fetch $file \([0-9a-f]\{64\}\).*/\1/p" "$build")
    mkdir -p "$dir" build/downloads
    if ! echo "$sha256  $dir/$file" | sha256sum --check --status 2> /dev/null; then
        for url in "$copy" "$archive" none; do
            [ "$url" != none ] || { echo "$file: no source gave the file" >&2; exit 1; }
            echo "$file: from $url"
            curl -sSfL --connect-timeout 20 --retry 3 -o "$part" "$url" || continue
            echo "$sha256  $part" | sha256sum --check --quiet && break
        done
        mv "$part" "$dir/$file"
    fi
    cp "$dir/$file" build/downloads/
    echo "$file: SHA-256 checked"
}

# The game's and the SDK's compilers, built from tools/compiler/ (their own downloads are
# checked by SHA-256 there). A run that is not a pull request keeps them in the cache for the
# next run with the same sources; a pull request only reads them.
build_compilers() {
    local key saved
    key=$(git rev-parse HEAD:tools/compiler)
    saved=$cache/compilers/$key
    if [ -d "$saved" ]; then
        mkdir -p build
        cp -a "$saved" build/compiler
        echo "compilers for tools/compiler ${key::10}: from the cache"
        return 0
    fi
    compiler_source
    quiet compilers tools/compiler/build.sh
    quiet compilers-sdk python3 tools/compiler/sdk/build.py
    echo "compilers for tools/compiler ${key::10}: built"
    [ "$event" != pull_request ] || return 0
    lock_cache
    if [ ! -d "$saved" ]; then
        rm -rf "$saved.part"
        mkdir -p "$cache/compilers"
        cp -a build/compiler "$saved.part"
        mv "$saved.part" "$saved"
    fi
    # Compilers of other sources beyond the three newest.
    # shellcheck disable=SC2012
    ls -dt "$cache"/compilers/*/ 2> /dev/null | tail -n +4 | while IFS= read -r old; do rm -rf "$old"; done
    unlock_cache
}

# The game built from each release's disc the agent has, byte for byte, and the reports made
# again from it must equal the committed ones. Nothing from a disc leaves the agent: the build
# stays in the workspace, what it keeps for the next runs in the agent's cache, nothing is uploaded.
job_build() {
    local version image built=0 iso
    for version in "${versions[@]}"; do
        # shellcheck disable=SC2086 # the table's two words
        if ! image=$(find_disc ${discs[$version]} 2> "$out/disc.txt"); then
            say "$version: not built"
            cat "$out/disc.txt"
            continue
        fi
        if [ "$built" = 0 ]; then
            say "Tools"
            sn_tool Ps2EeAs.exe "$sn_as_url" ee/bin/ps2eeas.exe "$sn_as_sha256"
            sn_tool ld.exe "$sn_ld_url" ee/bin/ld.exe "$sn_ld_sha256"
            build_compilers
            # One Wine server for the run, so the SN tools do not start one each.
            wineserver -p
            # What build.py reuses from run to run, kept on the agent (lib.sh, kept), each under a
            # key of everything that makes it: SN's objects (RAC2_ASM_CACHE) and the C objects.
            export RAC2_ASM_CACHE
            RAC2_ASM_CACHE=$(kept sn-objects)
            mkdir -p build
            ln -sfn "$(kept c-objects)" build/obj
        fi
        say "$version: $image"
        # Where tools/levels.py reads this release's disc.
        iso=$(python3 -c 'import sys; sys.path.insert(0, "tools"); import levels; print(levels.VERSIONS[sys.argv[1]]["iso"])' "$version")
        mkdir -p "$(dirname "$iso")"
        ln -sfn "$image" "$iso"
        quiet "dump-$version" python3 tools/levels.py dump --version "$version"
        echo "programs dumped"
        # Without the run's WINEPREFIX, build.py gives each program it builds at once a Wine prefix,
        # so a wineserver, of its own (its docstring): on the one prefix, eight programs' assemblers
        # queued behind one single-threaded wineserver for over its 900 s limit.
        env -u WINEPREFIX python3 tools/build.py all --strict --version "$version"
        quiet "report-$version" python3 tools/progress.py --version "$version"
        echo "report made"
        built=$((built + 1))
    done
    if [ "$built" = 0 ]; then
        echo "no disc on this agent: nothing was built (.crow/README.md, Discs)" >&2
        exit 1
    fi
    say "The programs' table and the reports equal the committed ones"
    if ! git diff --quiet -- config progress; then
        git diff --stat -- config progress >&2
        echo "these differ from what is committed: make the reports again (docs/build/building.md)" >&2
        exit 1
    fi
    echo "equal"
}

job_port() { openrac_reads rac2/decomp; }

# --- the job ---

case $job in
    publish)
        [ -n "$forgejo_repo_token" ] || { echo "publish needs the forgejo_repo_token secret (.crow/README.md)" >&2; exit 1; }
        setup_pixi
        ;;
    checks | progress) setup_pixi ;;
    # git for the clone; everything else comes with OpenRAC.
    port)
        bootstrap_download_tools
        command -v git > /dev/null || container_packages git
        ;;
    build) setup_debian "$debian_requirements" "${debian_packages[@]}" ;;
    *)
        echo "unknown job: $job" >&2
        exit 2
        ;;
esac
merge_target
"job_$job"
