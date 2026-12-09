"""Convert absolute install-plan keys to {BUNDLE_ROOT}-relative form."""
import json, os, sys

plan_path = sys.argv[1] if len(sys.argv) > 1 else r"D:\sn\dist\SageMath-10.10\sage-10.10\build\cp312\meson-info\intro-install_plan.json"
with open(plan_path, "r", encoding="utf8") as f:
    plan = json.load(f)
new = {}
changed = 0
for key, value in plan.get("targets", {}).items():
    if "{BUNDLE_ROOT}" not in key:
        low = key.lower()
        idx = low.find("\\sage-10.10\\")
        if idx > 1:
            key = "{BUNDLE_ROOT}" + key[idx:]
            changed += 1
    new[key] = value
plan["targets"] = new
with open(plan_path, "w", encoding="utf8") as f:
    json.dump(plan, f, indent=2)
print("plan keys rewritten:", changed, "of", len(new))