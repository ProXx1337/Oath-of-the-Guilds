"""Engine-independent sanity checks; not a C++ compilation or gameplay test."""
import json, re
from pathlib import Path
root = Path(__file__).resolve().parents[1]
src = root / "Source" / "OathOfTheGuilds"
project = json.loads((root / "OathOfTheGuilds.uproject").read_text())
assert project["EngineAssociation"] == "5.5"
assert any(p["Name"] == "GameplayAbilities" and p["Enabled"] for p in project["Plugins"])
for f in (src / "Public").rglob("*.h"):
    includes = re.findall(r'^#include "([^"]+)"', f.read_text(), re.M)
    assert includes[-1] == f.stem + ".generated.h", f
for f in src.rglob("*.cpp"):
    for path in re.findall(r'^#include "((?:Characters|Combat|World|UI)/[^"]+)"', f.read_text(), re.M):
        assert (src / "Public" / path).is_file(), (f, path)
input_ini = (root / "Config" / "DefaultInput.ini").read_text()
character = (src / "Private" / "Characters" / "OGCharacter.cpp").read_text()
for i in range(1,9):
    assert f'ActionName="Skill{i}"' in input_ini
    assert f'BindAction("Skill{i}"' in character
loadouts=(src / "Private" / "Characters" / "OGLoadouts.cpp").read_text()
arrays=re.findall(r'return\s*\{([^}]+)\}',loadouts)
skills=(src / "Public" / "Combat" / "OGSkills.h").read_text()
assert len(arrays)==2
for array in arrays:
    classes=re.findall(r'(UOG\w+)::StaticClass\(\)',array)
    assert len(set(classes))==8
    for cls in classes:
        assert f"class OATHOFTHEGUILDS_API {cls} :" in skills
print("OK: project JSON, plugin, UHT include order, local includes, 8 slot bindings, 2 unique 8-slot loadouts")
print("NOT TESTED: UBT/UHT build, PIE, replication, gameplay, packaging.")
