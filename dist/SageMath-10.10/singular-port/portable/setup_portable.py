#!/usr/bin/env python3
r"""setup_portable.py -- make the native Windows SageMath port relocatable (T80).

This tool generates root-relative ("portable") variants of the port activation
scripts and, in stage mode, installs them plus the editable-install path fixes
into a copied bundle tree.  It NEVER modifies the development originals:

  * env_sage_dev.bat                 -> <dest>\env_sage_dev.portable.bat
  * env\etc\conda\activate.d\*.bat   -> <dest>\activate.d\<name>.portable.bat
    (only hooks that contain absolute build paths are rewritten)
  * <dest>\layout.txt                -> bundle-relative layout description
  * <dest>\inventory.json            -> inventory of hard-coded references

In stage mode it additionally:
  * copies the generated scripts into <bundle>\singular-port\,
  * renames the absolute hooks in the bundle env to *.bat.disabled and installs
    the relative variants,
  * rewrites the meson-python editable loader and the meson install plan inside
    the bundle so that the moved Sage build keeps importing,
  * writes a conda/pip dependency manifest.

Subcommands:
  generate   write the portable scripts for a bundle (bundle optional)
  stage      generate + install into <bundle> (copied trees must exist)
  inspect    print the inventory of hard-coded paths in the source trees
  manifest   write conda/pip dependency manifests for an env
  verify     re-scan a prepared bundle for leftover absolute paths

Typical use:
  python portable\setup_portable.py stage --bundle-root D:\sage-bundle
  python portable\setup_portable.py verify --bundle-root D:\sage-bundle

Only the Python standard library is used, so any Python 3.9+ interpreter works.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import sys
from pathlib import Path

PROJECT = "native Windows SageMath port (Sage 10.10)"

# Default source locations on the current development machine.  Override them
# with the --*-root options when preparing a bundle from another source tree.
DEFAULT_SOURCE = {
    "sage": r"D:\sn\sage-10.10",
    "env": r"D:\Users\liyi\Documents\deepseek-harness\sagemath\native\miniforge3\envs\sage-dev",
    "winports": r"D:\sn\winports",
    "ports": r"D:\sn\singular-port",
    "data": r"D:\sn\winports\sage-data",
}

# Bundle-relative layout defaults (relative to the bundle root).
DEFAULT_REL = {
    "SAGE": "sage-10.10",
    "ENV": r"env\sage-dev",
    "WINPORTS": "winports",
    "DATA": "data",
    "PORTS": "singular-port",
}

BUILD_SUBDIR = os.path.join("build", "cp312")


def norm(path):
    """Normalise an absolute Windows path (no trailing separator)."""
    return os.path.normpath(os.path.abspath(str(path)))


def read_text(path):
    return Path(path).read_text(encoding="utf-8", errors="replace")


def write_crlf(path, lines):
    """Write a Windows batch file with CRLF endings."""
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    data = "\r\n".join(lines) + "\r\n"
    path.write_bytes(data.encode("utf-8"))


def write_text(path, text):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


def write_json(path, obj):
    write_text(path, json.dumps(obj, indent=2, ensure_ascii=False) + "\n")


class PortableSetup:
    """Generates / stages / verifies the relocatable scripts."""

    def __init__(self, args):
        self.args = args
        self.src = {
            "sage": norm(getattr(args, "sage_root", DEFAULT_SOURCE["sage"])),
            "env": norm(getattr(args, "env_root", DEFAULT_SOURCE["env"])),
            "winports": norm(getattr(args, "winports_root", DEFAULT_SOURCE["winports"])),
            "ports": norm(getattr(args, "ports_root", DEFAULT_SOURCE["ports"])),
            "data": norm(getattr(args, "data_root", DEFAULT_SOURCE["data"])),
        }
        self.bundle = norm(args.bundle_root) if getattr(args, "bundle_root", None) else None
        self.rel = {
            "SAGE": getattr(args, "sage_rel", None) or DEFAULT_REL["SAGE"],
            "ENV": getattr(args, "env_rel", None) or DEFAULT_REL["ENV"],
            "WINPORTS": getattr(args, "winports_rel", None) or DEFAULT_REL["WINPORTS"],
            "DATA": getattr(args, "data_rel", None) or DEFAULT_REL["DATA"],
            "PORTS": getattr(args, "ports_rel", None) or DEFAULT_REL["PORTS"],
        }
        self.roots = {}
        if self.bundle:
            for key, rel in self.rel.items():
                self.roots[key] = norm(os.path.join(self.bundle, rel))
            dest = getattr(args, "dest", None)
            self.dest = norm(dest) if dest else os.path.join(self.roots["PORTS"], "portable", "generated")
        else:
            dest = getattr(args, "dest", None)
            self.dest = norm(dest) if dest else os.path.join(self.src["ports"], "portable", "generated")
        self._subst = self._build_subst()

    # ------------------------------------------------------------------
    # path substitution
    # ------------------------------------------------------------------
    def _build_subst(self):
        pairs = []

        def add(old, new):
            if old and old not in [item[0] for item in pairs]:
                pairs.append((old, new))

        add(self.src["sage"], "%SAGE_PORTABLE_SAGE_ROOT%")
        add(self.src["sage"].replace("\\", "/"), "%SAGE_PORTABLE_SAGE_ROOT%")
        add(self.src["winports"], "%SAGE_PORTABLE_WINPORTS_ROOT%")
        add(self.src["winports"].replace("\\", "/"), "%SAGE_PORTABLE_WINPORTS_FWD%")
        add(self.src["env"], "%CONDA_PREFIX%")
        add(self.src["env"].replace("\\", "/"), "%CONDA_PREFIX%")
        add(self.src["ports"], "%SAGE_PORTABLE_PORTS_ROOT%")
        add(self.src["ports"].replace("\\", "/"), "%SAGE_PORTABLE_PORTS_ROOT%")
        # Short temp directory used by MSVC distutils for MAX_PATH reasons.
        pairs.append(('if not exist "D:\\t" mkdir "D:\\t"',
                      'if not exist "%SAGE_PORTABLE_TMP%" mkdir "%SAGE_PORTABLE_TMP%"'))
        pairs.append(('set "TMP=D:\\t"', 'set "TMP=%SAGE_PORTABLE_TMP%"'))
        pairs.append(('set "TEMP=D:\\t"', 'set "TEMP=%SAGE_PORTABLE_TMP%"'))
        pairs.sort(key=lambda item: len(item[0]), reverse=True)
        return pairs

    def apply_subst(self, text):
        changed = False
        for old, new in self._subst:
            if old in text:
                text = text.replace(old, new)
                changed = True
        return text, changed

    def has_source_prefix(self, text):
        for root in self.src.values():
            for variant in (root, root.replace("\\", "/"), root.replace("\\", "\\\\")):
                if variant and variant in text:
                    return True
        return False

    # ------------------------------------------------------------------
    # generated env_sage_dev.portable.bat
    # ------------------------------------------------------------------
    def rewrite_env_activation(self, text):
        lines = text.split("\n")
        out = []
        inserted = False
        for raw in lines:
            line = raw.rstrip("\r")
            stripped = line.strip()
            low = stripped.lower()
            if not inserted and stripped.startswith('set "CONDA_PREFIX='):
                out.extend(self._prologue())
                inserted = True
                continue
            if "vcvars64.bat" in low:
                out.append("call :portable_find_vcvars")
                continue
            if stripped.startswith('set "CONDA_PYTHON_EXE='):
                out.append('set "CONDA_PYTHON_EXE=%CONDA_PREFIX%\\python.exe"')
                out.append('@REM [portable] the base conda python is not bundled; use the env python.')
                continue
            new_line, _changed = self.apply_subst(line)
            out.append(new_line)
        if not inserted:
            raise SystemExit("ERROR: no CONDA_PREFIX assignment found in env_sage_dev.bat")
        out.append("")
        out.append("@REM ==== portable helper subroutines (T80) ====")
        out.append("exit /b 0")
        out.append("")
        out.extend(self._helpers())
        return out

    def _prologue(self):
        return [
            "@REM [portable][T80] Generated by setup_portable.py from env_sage_dev.bat.",
            "@REM [portable] All paths are derived from this script location (no absolute paths).",
            'for %%I in ("%~dp0.") do set "SAGE_PORTABLE_PORTS_ROOT=%%~fI"',
            'for %%I in ("%SAGE_PORTABLE_PORTS_ROOT%\\..") do set "SAGE_PORTABLE_BUNDLE_ROOT=%%~fI"',
            'set "SAGE_PORTABLE_LAYOUT=%SAGE_PORTABLE_PORTS_ROOT%\\portable\\layout.txt"',
            'if exist "%SAGE_PORTABLE_LAYOUT%" for /f "usebackq eol=# tokens=1,* delims==" %%A in ("%SAGE_PORTABLE_LAYOUT%") do (',
            '    if /i "%%A"=="SAGE" call :portable_set_path SAGE_PORTABLE_SAGE_ROOT "%%B"',
            '    if /i "%%A"=="ENV" call :portable_set_path SAGE_PORTABLE_ENV_ROOT "%%B"',
            '    if /i "%%A"=="WINPORTS" call :portable_set_path SAGE_PORTABLE_WINPORTS_ROOT "%%B"',
            '    if /i "%%A"=="DATA" call :portable_set_path SAGE_PORTABLE_DATA_ROOT "%%B"',
            ')',
            'if not defined SAGE_PORTABLE_SAGE_ROOT for %%I in ("%SAGE_PORTABLE_BUNDLE_ROOT%\\sage-10.10") do set "SAGE_PORTABLE_SAGE_ROOT=%%~fI"',
            'if not defined SAGE_PORTABLE_ENV_ROOT for %%I in ("%SAGE_PORTABLE_BUNDLE_ROOT%\\env\\sage-dev") do set "SAGE_PORTABLE_ENV_ROOT=%%~fI"',
            'if not defined SAGE_PORTABLE_WINPORTS_ROOT for %%I in ("%SAGE_PORTABLE_BUNDLE_ROOT%\\winports") do set "SAGE_PORTABLE_WINPORTS_ROOT=%%~fI"',
            'if not defined SAGE_PORTABLE_DATA_ROOT for %%I in ("%SAGE_PORTABLE_BUNDLE_ROOT%\\data") do set "SAGE_PORTABLE_DATA_ROOT=%%~fI"',
            'if not defined SAGE_PORTABLE_TMP for %%I in ("%SAGE_PORTABLE_BUNDLE_ROOT%\\tmp") do set "SAGE_PORTABLE_TMP=%%~fI"',
            'if not defined SAGE_PORTABLE_WINPORTS_FWD set "SAGE_PORTABLE_WINPORTS_FWD=%SAGE_PORTABLE_WINPORTS_ROOT:\\=/%"',
            'set "CONDA_PREFIX=%SAGE_PORTABLE_ENV_ROOT%"',
            'if not exist "%CONDA_PREFIX%\\python.exe" (',
            '    echo [portable] ERROR: relocated env python not found: %CONDA_PREFIX%\\python.exe',
            "    exit /b 2",
            ")",
        ]

    def _helpers(self):
        return [
            ":portable_set_path",
            "@REM [portable] %1 = target variable name, %2 = layout value.",
            "@REM [portable] Detect an absolute drive path by its drive letter (second character).",
            'set "PORTABLE_LAYOUT_ARG=%~2"',
            'if "%PORTABLE_LAYOUT_ARG:~1,1%"==":" (',
            '    for %%P in ("%PORTABLE_LAYOUT_ARG%") do set "%~1=%%~fP"',
            ") else (",
            '    for %%P in ("%SAGE_PORTABLE_BUNDLE_ROOT%\\%PORTABLE_LAYOUT_ARG%") do set "%~1=%%~fP"',
            ")",
            "exit /b 0",
            "",
            ":portable_find_vcvars",
            "@REM [portable] MSVC is only needed for in-place compilation (Cython/distutils).",
            "@REM [portable] Auto-detect vcvars64.bat; absence is not fatal at run time.",
            'if defined SAGE_PORT_VCVARS if exist "%SAGE_PORT_VCVARS%" (',
            '    call "%SAGE_PORT_VCVARS%" >nul 2>&1',
            "    exit /b 0",
            ")",
            'set "PORTABLE_VSWHERE=%ProgramFiles(x86)%\\Microsoft Visual Studio\\Installer\\vswhere.exe"',
            'if exist "%PORTABLE_VSWHERE%" (',
            '    "%PORTABLE_VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find VC\\Auxiliary\\Build\\vcvars64.bat > "%TEMP%\\portable_vcvars.txt" 2>nul',
            '    for /f "usebackq delims=" %%V in ("%TEMP%\\portable_vcvars.txt") do if exist "%%V" call "%%V" >nul 2>&1',
            '    del "%TEMP%\\portable_vcvars.txt" >nul 2>&1',
            ")",
            'for %%P in ("%ProgramFiles%\\Microsoft Visual Studio\\2022\\BuildTools" "%ProgramFiles%\\Microsoft Visual Studio\\2022\\Community" "%ProgramFiles%\\Microsoft Visual Studio\\2022\\Professional" "%ProgramFiles%\\Microsoft Visual Studio\\2022\\Enterprise" "%ProgramFiles(x86)%\\Microsoft Visual Studio\\2019\\BuildTools") do if exist "%%~P\\VC\\Auxiliary\\Build\\vcvars64.bat" call "%%~P\\VC\\Auxiliary\\Build\\vcvars64.bat" >nul 2>&1',
            "exit /b 0",
        ]

    # ------------------------------------------------------------------
    # generated activate.d hooks
    # ------------------------------------------------------------------
    def _hook_preamble(self, name):
        lines = [
            "@REM [portable][T80] Generated by setup_portable.py from " + name + ".",
            "@REM [portable] Paths are bundle-relative; they are provided by env_sage_dev.portable.bat",
            "@REM [portable] or reconstructed here from %CONDA_PREFIX% when conda activates directly.",
            'if not defined SAGE_PORTABLE_BUNDLE_ROOT for %%I in ("%CONDA_PREFIX%\\..\\..") do set "SAGE_PORTABLE_BUNDLE_ROOT=%%~fI"',
            'if not defined SAGE_PORTABLE_SAGE_ROOT for %%I in ("%SAGE_PORTABLE_BUNDLE_ROOT%\\sage-10.10") do set "SAGE_PORTABLE_SAGE_ROOT=%%~fI"',
            'if not defined SAGE_PORTABLE_WINPORTS_ROOT for %%I in ("%SAGE_PORTABLE_BUNDLE_ROOT%\\winports") do set "SAGE_PORTABLE_WINPORTS_ROOT=%%~fI"',
            'if not defined SAGE_PORTABLE_PORTS_ROOT for %%I in ("%SAGE_PORTABLE_BUNDLE_ROOT%\\singular-port") do set "SAGE_PORTABLE_PORTS_ROOT=%%~fI"',
            'if not defined SAGE_PORTABLE_TMP for %%I in ("%SAGE_PORTABLE_BUNDLE_ROOT%\\tmp") do set "SAGE_PORTABLE_TMP=%%~fI"',
            'if not defined SAGE_PORTABLE_WINPORTS_FWD set "SAGE_PORTABLE_WINPORTS_FWD=%SAGE_PORTABLE_WINPORTS_ROOT:\\=/%"',
        ]
        if name == "zz_offline_tools.bat":
            lines.append('if not exist "%SAGE_PORTABLE_TMP%" mkdir "%SAGE_PORTABLE_TMP%"')
        return lines

    def rewrite_hook(self, name, text):
        lines = text.split("\n")
        out = []
        changed = False
        for raw in lines:
            line = raw.rstrip("\r")
            if re.match(r'\s*set\s+"POLYTOPE_DATA_DIR=', line):
                out.append("@REM [portable] 4d polytope data is external; keep it outside the bundle if needed.")
                out.append('if not defined SAGE_PORTABLE_DATA_ROOT for %%I in ("%SAGE_PORTABLE_BUNDLE_ROOT%\\data") do set "SAGE_PORTABLE_DATA_ROOT=%%~fI"')
                out.append('if not defined POLYTOPE_DATA_DIR set "POLYTOPE_DATA_DIR=%SAGE_PORTABLE_DATA_ROOT%\\reflexive_polytopes"')
                changed = True
                continue
            new_line, was_changed = self.apply_subst(line)
            if was_changed:
                changed = True
            out.append(new_line)
        if not changed:
            return None
        joined = "\n".join(out)
        if self.has_source_prefix(joined):
            raise SystemExit("ERROR: %s still contains a source absolute path after rewriting" % name)
        # Insert the preamble just after the leading @echo off / comments block.
        idx = 0
        while idx < len(out):
            stripped = out[idx].strip().lower()
            if stripped == "" or stripped.startswith("@echo") or stripped.startswith("@rem") or stripped.startswith("rem "):
                idx += 1
                continue
            break
        return out[:idx] + self._hook_preamble(name) + out[idx:]

    # ------------------------------------------------------------------
    # generate / stage
    # ------------------------------------------------------------------
    def generate(self):
        dest = Path(self.dest)
        (dest / "activate.d").mkdir(parents=True, exist_ok=True)

        env_activation = Path(self.src["ports"]) / "env_sage_dev.bat"
        if not env_activation.exists():
            raise SystemExit("ERROR: source activation script not found: %s" % env_activation)
        lines = self.rewrite_env_activation(read_text(env_activation))
        write_crlf(dest / "env_sage_dev.portable.bat", lines)

        generated_hooks = []
        hooks_dir = Path(self.src["env"]) / "etc" / "conda" / "activate.d"
        if hooks_dir.is_dir():
            for hook in sorted(hooks_dir.glob("*.bat")):
                generated = self.rewrite_hook(hook.name, read_text(hook))
                if generated is not None:
                    out_name = hook.stem + ".portable.bat"
                    write_crlf(dest / "activate.d" / out_name, generated)
                    generated_hooks.append({
                        "source": str(hook),
                        "generated": out_name,
                        "absolute_hook_disabled_name": hook.name + ".disabled",
                    })
        self.write_layout(dest / "layout.txt")
        inventory = self.inventory()
        write_json(dest / "inventory.json", inventory)
        import datetime
        report = {
            "tool": "setup_portable.py",
            "project": PROJECT,
            "generated_at": datetime.datetime.now().isoformat(timespec="seconds"),
            "dest": str(dest),
            "bundle_root": self.bundle,
            "sources": self.src,
            "rel_layout": self.rel,
            "generated_scripts": ["env_sage_dev.portable.bat"] + [item["generated"] for item in generated_hooks],
            "generated_hooks": generated_hooks,
            "inventory_summary": inventory.get("summary"),
        }
        write_json(dest / "generate_report.json", report)
        print("[generate] dest: %s" % dest)
        print("[generate] wrote env_sage_dev.portable.bat")
        for hook in generated_hooks:
            print("[generate] wrote activate.d/%s" % hook["generated"])
        print("[generate] inventory: %s" % inventory.get("summary"))
        return report

    def write_layout(self, path):
        lines = [
            "# Portable bundle layout (T80).  Values are relative to the bundle root;",
            "# absolute drive paths are accepted as well.  Regenerate with:",
            "#   python portable\\setup_portable.py stage --bundle-root <bundle>",
            "#",
            "# SAGE     : Sage source tree with the editable meson build inside build\\cp312",
            "# ENV      : relocated conda environment (contains python.exe)",
            "# WINPORTS : native external tools (GAP, Graphviz, MiKTeX, Maxima, ...)",
            "# DATA     : optional 4d reflexive-polytope data (may live outside the bundle)",
            "SAGE=" + self.rel["SAGE"],
            "ENV=" + self.rel["ENV"],
            "WINPORTS=" + self.rel["WINPORTS"],
            "DATA=" + self.rel["DATA"],
        ]
        write_text(path, "\n".join(lines) + "\n")

    def stage(self):
        if not self.bundle:
            raise SystemExit("ERROR: stage requires --bundle-root")
        force = bool(getattr(self.args, "force", False))
        self.generate()
        actions = []

        ports_dest = Path(self.roots["PORTS"])
        (ports_dest / "portable").mkdir(parents=True, exist_ok=True)
        copies = [
            (Path(self.dest) / "env_sage_dev.portable.bat", ports_dest / "env_sage_dev.portable.bat"),
            (Path(self.src["ports"]) / "portable_sage.bat", ports_dest / "portable_sage.bat"),
            (Path(self.dest) / "layout.txt", ports_dest / "portable" / "layout.txt"),
            (Path(self.src["ports"]) / "portable" / "setup_portable.py", ports_dest / "portable" / "setup_portable.py"),
        ]
        for source, target in copies:
            if not source.exists():
                actions.append("SKIP missing source: %s" % source)
                continue
            if target.exists() and not force and target.resolve() != source.resolve():
                actions.append("KEEP existing: %s" % target)
                continue
            if source.resolve() == target.resolve():
                continue
            shutil.copy2(source, target)
            actions.append("COPY %s -> %s" % (source.name, target))

        # Install the relative activation hooks into the bundle environment.
        hooks_dest = Path(self.roots["ENV"]) / "etc" / "conda" / "activate.d"
        gen_hooks = sorted((Path(self.dest) / "activate.d").glob("*.portable.bat"))
        if hooks_dest.is_dir():
            for generated in gen_hooks:
                original_name = generated.name.replace(".portable.bat", ".bat")
                original = hooks_dest / original_name
                disabled = hooks_dest / (original_name + ".disabled")
                if original.exists() and not disabled.exists():
                    original.rename(disabled)
                    actions.append("RENAME %s -> %s" % (original_name, disabled.name))
                elif original.exists():
                    actions.append("KEEP %s (already staged)" % disabled.name)
                target = hooks_dest / generated.name
                shutil.copy2(generated, target)
                actions.append("COPY %s" % generated.name)
        else:
            actions.append("SKIP hooks: %s does not exist (copy the env tree first)" % hooks_dest)

        actions.extend(self.patch_editable_loader())
        actions.extend(self.patch_install_plan())
        manifest_dir = ports_dest / "portable" / "manifest"
        actions.extend(self.write_manifest(manifest_dir))

        report = {
            "tool": "setup_portable.py",
            "stage": True,
            "bundle_root": self.bundle,
            "dest": self.dest,
            "actions": actions,
        }
        write_json(ports_dest / "portable" / "stage_report.json", report)
        for action in actions:
            print("[stage] " + action)
        print("[stage] bundle: %s" % self.bundle)
        return report

    # ------------------------------------------------------------------
    # bundle-internal patches
    # ------------------------------------------------------------------
    def patch_editable_loader(self):
        actions = []
        env = Path(self.roots["ENV"])
        loader = env / "Lib" / "site-packages" / "_sagemath_editable_loader.py"
        if not loader.exists():
            return ["SKIP editable loader: %s not found (copy the env first)" % loader]
        old_build = os.path.join(self.src["sage"], BUILD_SUBDIR)
        new_build = os.path.join(self.roots["SAGE"], BUILD_SUBDIR)
        raw = loader.read_text(encoding="utf-8", errors="replace")
        old_esc = old_build.replace("\\", "\\\\")
        new_esc = new_build.replace("\\", "\\\\")
        backup = Path(str(loader) + ".portable-orig")
        if old_esc in raw:
            if not backup.exists():
                shutil.copy2(loader, backup)
            loader.write_text(raw.replace(old_esc, new_esc), encoding="utf-8")
            actions.append("PATCH editable loader build path -> %s" % new_esc)
        elif old_build in raw:
            if not backup.exists():
                shutil.copy2(loader, backup)
            loader.write_text(raw.replace(old_build, new_build), encoding="utf-8")
            actions.append("PATCH editable loader build path -> %s" % new_build)
        elif new_esc in raw or new_build in raw:
            actions.append("KEEP editable loader (already relocated)")
        else:
            actions.append("WARN editable loader: no reference to %s (check manually)" % old_build)
        return actions

    def patch_install_plan(self):
        actions = []
        plan = Path(self.roots["SAGE"]) / BUILD_SUBDIR / "meson-info" / "intro-install_plan.json"
        if not plan.exists():
            return ["SKIP meson install plan: %s not found (copy the Sage tree first)" % plan]
        raw = plan.read_text(encoding="utf-8-sig", errors="replace")
        old = os.path.normpath(self.src["sage"])
        new = os.path.normpath(self.roots["SAGE"])
        old_esc = old.replace("\\", "\\\\")
        new_esc = new.replace("\\", "\\\\")
        if old not in raw and old_esc not in raw:
            if new in raw or new_esc in raw:
                return ["KEEP meson install plan (already relocated)"]
            return ["WARN meson install plan: source root not found in %s" % plan]
        data = json.loads(raw)
        count = [0]

        def fix(value):
            if isinstance(value, str):
                if old in value:
                    count[0] += 1
                    return value.replace(old, new)
                return value
            if isinstance(value, list):
                return [fix(item) for item in value]
            if isinstance(value, dict):
                fixed = {}
                for key, item in value.items():
                    new_key = fix(key) if isinstance(key, str) else key
                    fixed[new_key] = fix(item)
                return fixed
            return value

        fixed = fix(data)
        backup = Path(str(plan) + ".portable-orig")
        if not backup.exists():
            shutil.copy2(plan, backup)
        plan.write_text(json.dumps(fixed, separators=(",", ":")), encoding="utf-8")
        actions.append("PATCH meson install plan: %d path(s) rewritten" % count[0])
        return actions

    # ------------------------------------------------------------------
    # dependency manifest
    # ------------------------------------------------------------------
    def write_manifest(self, out_dir):
        actions = []
        env = Path(self.roots["ENV"]) if "ENV" in self.roots else Path(self.src["env"])
        out = Path(out_dir)
        out.mkdir(parents=True, exist_ok=True)

        conda_rows = []
        meta = env / "conda-meta"
        if meta.is_dir():
            for item in sorted(meta.glob("*.json")):
                try:
                    data = json.loads(item.read_text(encoding="utf-8", errors="replace"))
                except (OSError, ValueError):
                    continue
                conda_rows.append({
                    "name": data.get("name", item.stem.rsplit("-", 2)[0]),
                    "version": data.get("version", ""),
                    "build": data.get("build", ""),
                    "channel": data.get("channel", ""),
                    "subdir": data.get("subdir", "win-64"),
                    "url": data.get("url", ""),
                })
        tsv = ["name\tversion\tbuild\tchannel\tsubdir\turl"]
        for row in conda_rows:
            tsv.append("\t".join([row["name"], row["version"], row["build"],
                                  row["channel"], row["subdir"], row["url"]]))
        write_text(out / "conda_manifest.txt", "\n".join(tsv) + "\n")

        urls = []
        for row in conda_rows:
            url = row["url"]
            if url and url.startswith("http"):
                urls.append(url)
            elif row["channel"].startswith("http"):
                urls.append("%s/%s/%s-%s-%s.tar.bz2" % (row["channel"], row["subdir"],
                                                       row["name"], row["version"], row["build"]))
        explicit = [
            "# This file may be used to create an environment using:",
            "#   $ conda create --name <env> --file <this file>",
            "# platform: win-64",
            "# generated by setup_portable.py from %s" % env,
            "@EXPLICIT",
        ] + urls
        write_text(out / "conda_explicit.txt", "\n".join(explicit) + "\n")

        pip_rows = []
        site = env / "Lib" / "site-packages"
        if site.is_dir():
            for dist in sorted(site.glob("*.dist-info")):
                metadata = dist / "METADATA"
                name = version = ""
                try:
                    with open(metadata, encoding="utf-8", errors="replace") as handle:
                        for line in handle:
                            if line.startswith("Name: ") and not name:
                                name = line[6:].strip()
                            elif line.startswith("Version: ") and not version:
                                version = line[9:].strip()
                            if name and version:
                                break
                except OSError:
                    continue
                if name:
                    pip_rows.append((name, version))
        write_text(out / "pip_manifest.txt",
                   "\n".join("%s\t%s" % row for row in pip_rows) + "\n")

        write_json(out / "manifest_report.json", {
            "env_root": str(env),
            "conda_packages": len(conda_rows),
            "conda_explicit_urls": len(urls),
            "pip_packages": len(pip_rows),
        })
        actions.append("MANIFEST conda=%d pip=%d -> %s" % (len(conda_rows), len(pip_rows), out))
        return actions

    # ------------------------------------------------------------------
    # inventory
    # ------------------------------------------------------------------
    def inventory(self):
        import datetime
        inv = {"sources": self.src, "generated_at": datetime.datetime.now().isoformat(timespec="seconds"),
               "activate_d": [], "console_scripts": {}, "editable_loader": {},
               "meson_install_plan": {}, "pth_files": [], "summary": {}}
        hooks_dir = Path(self.src["env"]) / "etc" / "conda" / "activate.d"
        if hooks_dir.is_dir():
            for hook in sorted(hooks_dir.glob("*.bat")):
                text = read_text(hook)
                prefix_hits = []
                for key, root in self.src.items():
                    for variant in (root, root.replace("\\", "/"), root.replace("\\", "\\\\")):
                        if variant and variant in text:
                            prefix_hits.append(key)
                            break
                inv["activate_d"].append({"file": hook.name,
                                          "absolute_roots": sorted(set(prefix_hits))})

        loader = Path(self.src["env"]) / "Lib" / "site-packages" / "_sagemath_editable_loader.py"
        if loader.exists():
            text = read_text(loader)
            old_build = os.path.join(self.src["sage"], BUILD_SUBDIR)
            inv["editable_loader"] = {
                "file": str(loader),
                "embedded_build_path_occurrences": (text.count(old_build.replace("\\", "\\\\"))
                                                    + text.count(old_build)),
            }
        plan = Path(self.src["sage"]) / BUILD_SUBDIR / "meson-info" / "intro-install_plan.json"
        if plan.exists():
            raw = read_text(plan)
            old_sage = os.path.normpath(self.src["sage"])
            inv["meson_install_plan"] = {
                "file": str(plan),
                "size_mb": round(plan.stat().st_size / 1e6, 2),
                "source_path_occurrences": (raw.count(old_sage.replace("\\", "\\\\"))
                                            + raw.count(old_sage)),
            }
        site = Path(self.src["env"]) / "Lib" / "site-packages"
        if site.is_dir():
            inv["pth_files"] = [item.name for item in sorted(site.glob("*.pth"))]

        scripts = Path(self.src["env"]) / "Scripts"
        total = 0
        with_shebang = 0
        samples = []
        if scripts.is_dir():
            for item in sorted(scripts.glob("*.exe")):
                total += 1
                try:
                    data = item.read_bytes()
                except OSError:
                    continue
                idx = data.find(b"#!D:")
                if idx >= 0:
                    with_shebang += 1
                    if len(samples) < 5:
                        end = data.find(b"\n", idx)
                        samples.append({"file": item.name,
                                        "shebang": data[idx:end if end > 0 else idx + 160].decode("latin-1")})
        inv["console_scripts"] = {"total_exe": total,
                                  "with_absolute_shebang": with_shebang,
                                  "samples": samples}
        inv["summary"] = {
            "activate_d_hooks_with_absolute_paths": [item["file"] for item in inv["activate_d"]
                                                     if item["absolute_roots"]],
            "editable_loader_build_path_occurrences":
                inv["editable_loader"].get("embedded_build_path_occurrences", 0),
            "meson_install_plan_source_path_occurrences":
                inv["meson_install_plan"].get("source_path_occurrences", 0),
            "console_scripts_with_absolute_shebang": "%d/%d" % (with_shebang, total),
        }
        return inv

    # ------------------------------------------------------------------
    # verification
    # ------------------------------------------------------------------
    def verify(self):
        if not self.bundle:
            raise SystemExit("ERROR: verify requires --bundle-root")
        ports = Path(self.roots["PORTS"])
        env = Path(self.roots["ENV"])
        sage = Path(self.roots["SAGE"])
        results = []

        def check(label, path, required=True):
            ok = Path(path).exists()
            results.append((label, ok, required, str(path)))
            return ok

        check("launcher", ports / "portable_sage.bat")
        check("portable activation script", ports / "env_sage_dev.portable.bat")
        check("portable layout file", ports / "portable" / "layout.txt")
        check("setup script copy", ports / "portable" / "setup_portable.py")
        check("sage tree (sage executable)", sage / "sage")
        check("sage editable build", sage / BUILD_SUBDIR)
        check("meson install plan", sage / BUILD_SUBDIR / "meson-info" / "intro-install_plan.json")
        check("conda env python", env / "python.exe")
        check("conda env editable loader",
              env / "Lib" / "site-packages" / "_sagemath_editable_loader.py")
        hooks = sorted((env / "etc" / "conda" / "activate.d").glob("*.portable.bat"))
        results.append(("portable activation hooks installed", bool(hooks), True,
                        ", ".join(item.name for item in hooks)))
        check("winports tree", Path(self.roots["WINPORTS"]))
        check("data (optional, may be external)", Path(self.roots["DATA"]), required=False)
        local_override = ports / "portable" / "layout.local.txt"
        if local_override.exists():
            results.append(("bundle must not contain a dev layout.local.txt", False, True,
                            str(local_override)))

        stale = []
        candidates = [ports / "portable_sage.bat", ports / "env_sage_dev.portable.bat"]
        candidates += list((env / "etc" / "conda" / "activate.d").glob("*.portable.bat"))
        for item in candidates:
            if item.exists() and self.has_source_prefix(read_text(item)):
                stale.append(str(item))
        loader = env / "Lib" / "site-packages" / "_sagemath_editable_loader.py"
        old_build = os.path.join(self.src["sage"], BUILD_SUBDIR)
        if loader.exists():
            text = read_text(loader)
            if old_build.replace("\\", "\\\\") in text or old_build in text:
                stale.append(str(loader))
        plan = sage / BUILD_SUBDIR / "meson-info" / "intro-install_plan.json"
        if plan.exists():
            raw = read_text(plan)
            old_sage = os.path.normpath(self.src["sage"])
            if old_sage in raw or old_sage.replace("\\", "\\\\") in raw:
                stale.append(str(plan))

        print("[verify] bundle root: %s" % self.bundle)
        failures = 0
        for label, ok, required, detail in results:
            if ok:
                print("[verify]   OK       %-38s %s" % (label, detail))
            elif required:
                failures += 1
                print("[verify]   MISSING  %-38s %s" % (label, detail))
            else:
                print("[verify]   OPTIONAL %-38s %s" % (label, detail))
        if stale:
            failures += 1
            print("[verify]   STALE    absolute source paths still present in:")
            for item in stale:
                print("[verify]              %s" % item)
        else:
            print("[verify]   OK       no absolute source paths found in the bundle scripts")
        if failures:
            print("[verify] RESULT: FAIL (%d problem group(s))" % failures)
            return 1
        print("[verify] RESULT: PASS")
        return 0


def add_source_args(parser):
    parser.add_argument("--sage-root", default=DEFAULT_SOURCE["sage"], help="source Sage tree")
    parser.add_argument("--env-root", default=DEFAULT_SOURCE["env"], help="source conda env")
    parser.add_argument("--winports-root", default=DEFAULT_SOURCE["winports"], help="source winports tree")
    parser.add_argument("--ports-root", default=DEFAULT_SOURCE["ports"], help="source port scripts tree")
    parser.add_argument("--data-root", default=DEFAULT_SOURCE["data"], help="source external data tree")


def add_layout_args(parser):
    parser.add_argument("--bundle-root", required=True, help="bundle root directory")
    parser.add_argument("--dest", default=None,
                        help="generated script dir (default <ports>/portable/generated)")
    parser.add_argument("--sage-rel", default=None, help="Sage tree path relative to bundle root")
    parser.add_argument("--env-rel", default=None, help="env path relative to bundle root")
    parser.add_argument("--winports-rel", default=None, help="winports path relative to bundle root")
    parser.add_argument("--data-rel", default=None, help="data path relative to bundle root")
    parser.add_argument("--ports-rel", default=None, help="ports tree path relative to bundle root")


def build_parser():
    parser = argparse.ArgumentParser(description="Relocatable bundle helper for the %s." % PROJECT)
    sub = parser.add_subparsers(dest="command", required=True)

    gen = sub.add_parser("generate", help="write the portable scripts")
    add_source_args(gen)
    gen.add_argument("--bundle-root", default=None, help="bundle root (optional for generate)")
    gen.add_argument("--dest", default=None, help="output dir (default <ports>/portable/generated)")
    gen.add_argument("--sage-rel", default=None)
    gen.add_argument("--env-rel", default=None)
    gen.add_argument("--winports-rel", default=None)
    gen.add_argument("--data-rel", default=None)
    gen.add_argument("--ports-rel", default=None)

    stage = sub.add_parser("stage", help="generate and install into a copied bundle")
    add_source_args(stage)
    add_layout_args(stage)
    stage.add_argument("--force", action="store_true", help="overwrite existing staged scripts")

    inspect = sub.add_parser("inspect", help="print the hard-coded path inventory")
    add_source_args(inspect)
    inspect.add_argument("--out", default=None, help="optional JSON output file")

    manifest = sub.add_parser("manifest", help="write conda/pip manifests")
    manifest.add_argument("--env-root", default=DEFAULT_SOURCE["env"])
    manifest.add_argument("--out-dir", default=None,
                          help="output directory (default <ports-root>/portable/manifest)")
    manifest.add_argument("--ports-root", default=DEFAULT_SOURCE["ports"])
    manifest.add_argument("--winports-root", default=DEFAULT_SOURCE["winports"])
    manifest.add_argument("--sage-root", default=DEFAULT_SOURCE["sage"])
    manifest.add_argument("--data-root", default=DEFAULT_SOURCE["data"])

    verify = sub.add_parser("verify", help="re-scan a prepared bundle")
    add_source_args(verify)
    add_layout_args(verify)
    return parser


def main(argv=None):
    parser = build_parser()
    args = parser.parse_args(argv)
    setup = PortableSetup(args)
    if args.command == "generate":
        report = setup.generate()
        print("[generate] summary: %s" % json.dumps(report["inventory_summary"], ensure_ascii=False))
        return 0
    if args.command == "stage":
        setup.stage()
        return 0
    if args.command == "inspect":
        inventory = setup.inventory()
        print(json.dumps(inventory, indent=2, ensure_ascii=False))
        if args.out:
            write_json(args.out, inventory)
            print("[inspect] written %s" % args.out)
        return 0
    if args.command == "manifest":
        setup.roots = {"ENV": norm(args.env_root)}
        out_dir = args.out_dir or os.path.join(norm(args.ports_root), "portable", "manifest")
        setup.write_manifest(out_dir)
        return 0
    if args.command == "verify":
        return setup.verify()
    parser.error("unknown command")
    return 2


if __name__ == "__main__":
    sys.exit(main())
