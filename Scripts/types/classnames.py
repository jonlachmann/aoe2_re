"""Source names for the binary-derived class labels (structure pass 1).

data/class_map.json and data/function_map.json label classes by binary evidence
(C_vt622368, C_cluster_45DF20, ...). Structure pass 1 gave the source definitions their
engine names; data/types/class_renames.json maps label -> source name. The type tools load
the maps through here so their class keys are the names the source uses.

    from classnames import R, class_map, function_map, OLD
"""
import json, os

_ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def renames(root=None):
    p = os.path.join(root or _ROOT, "data", "types", "class_renames.json")
    try:
        return json.load(open(p))
    except OSError:
        return {}


RENAMES = renames()
OLD = {v: k for k, v in RENAMES.items()}     # source name -> label


def R(name):
    """Label (or any name) -> the name the source uses now."""
    return RENAMES.get(name, name)


def class_map(root=None):
    cm = json.load(open(os.path.join(root or _ROOT, "data", "class_map.json")))
    rn = renames(root)
    for c in cm:
        c["label"] = c["class"]
        c["class"] = rn.get(c["class"], c["class"])
    return cm


def function_map(root=None):
    fm = json.load(open(os.path.join(root or _ROOT, "data", "function_map.json")))
    rn = renames(root)
    for f in fm:
        if f.get("class"):
            f["class"] = rn.get(f["class"], f["class"])
        if f.get("slot_classes"):
            f["slot_classes"] = [rn.get(x, x) for x in f["slot_classes"]]
    return fm
