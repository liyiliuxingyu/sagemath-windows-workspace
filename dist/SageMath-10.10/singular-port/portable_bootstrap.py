"""Make the portable SageMath bundle runnable from any directory.

Rewrites the meson-python editable loader and the meson install plan so that
they point at the directory that is actually running (absolute paths),
creates the rebuild-skip sentinel and the optional marker directories.
Idempotent and cheap; executed by the root launcher before Sage starts.
"""
import json
import os
import re
import sys

MARKER = "_SAGE_BUNDLE_ROOT"


def root_from_argv():
    if len(sys.argv) > 1:
        return os.path.abspath(sys.argv[1])
    here = os.path.dirname(os.path.abspath(__file__))
    return os.path.dirname(here)


def loader_file(bundle):
    return os.path.join(bundle, "env", "sage-dev", "Lib", "site-packages",
                        "_sagemath_editable_loader.py")


def patch_loader(bundle, root):
    path = loader_file(bundle)
    text = open(path, encoding="utf-8").read()
    marker_line = MARKER + " = " + repr(root)
    if MARKER not in text:
        insert = ("\n" + marker_line + "\n"
                  "_SAGE_BUILD_PATH = os.path.join(_SAGE_BUNDLE_ROOT, "
                  "'sage-10.10', 'build', 'cp312')\n")
        anchor = "\nclass Node(NodeBase):"
        text = text.replace(anchor, insert + anchor, 1)
    else:
        text = re.sub(r"^_SAGE_BUNDLE_ROOT = .*$", lambda m: marker_line,
                      text, count=1, flags=re.M)
    open(path, "w", encoding="utf-8", newline="\n").write(text)


def patch_plan(bundle, root):
    plan_path = os.path.join(bundle, "sage-10.10", "build", "cp312",
                             "meson-info", "intro-install_plan.json")
    if not os.path.exists(plan_path):
        return
    with open(plan_path, "r", encoding="utf8") as f:
        plan = json.load(f)
    targets = plan.get("targets", {})
    new = {}
    for key, value in targets.items():
        if key.startswith("{BUNDLE_ROOT}"):
            key = root + key[len("{BUNDLE_ROOT}"):]
        elif not key.startswith(root):
            idx = key.lower().find("\\sage-10.10\\")
            if idx > 1:
                key = root + key[idx:]
        new[key] = value
    if new != targets:
        plan["targets"] = new
        with open(plan_path, "w", encoding="utf8") as f:
            json.dump(plan, f, indent=2)


def ensure(bundle):
    for rel in ["singular-port/install", "data"]:
        os.makedirs(os.path.join(bundle, *rel.split("/")), exist_ok=True)
    meson_info = os.path.join(bundle, "sage-10.10", "build", "cp312",
                              "meson-info")
    os.makedirs(meson_info, exist_ok=True)
    sentinel = os.path.join(meson_info, "sage-skip-rebuild")
    if not os.path.exists(sentinel):
        open(sentinel, "w").close()


def main():
    root = root_from_argv()
    patch_loader(root, root)
    patch_plan(root, root)
    ensure(root)
    return 0


if __name__ == "__main__":
    sys.exit(main())
