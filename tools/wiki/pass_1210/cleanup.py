"""Writes cleanup1210.json: fixes for editor notes left in pages (placeholder rows, "please rephrase" notes, empty list items).
python cleanup.py <out.json>; then pass the file to apply.py like the audit's edits."""
import json, sys

E = [
    {"slug": "tactical-shotgun", "field": "lead", "old": "The **Tactical Shotgun** is fuckin' OP in Twelve Weeks.",
     "new": "The **Tactical Shotgun** is a pump-action shotgun and one of the strongest close-range guns in Twelve Weeks: two chest hits down out to about 14 m."},
    {"slug": "bow", "field": "section", "h": "Similar weapons",
     "old": "| {icon: assets/wiki/weapons/vintage-rifle-large.png} | hunting rifle | idk what to put here\n| {icon: assets/wiki/weapons/frontier-hd.png} [[frontier-rifle]] | {TODO} | {TODO} |",
     "new": "| {icon: assets/wiki/weapons/crossbow.png} [[crossbow|Crossbow]] | 3 | bought; silent bolts that keep the target bleeding |\n"
            "| {icon: assets/wiki/weapons/vintage-rifle-hd.png} [[vintage-rifle|Vintage Rifle]] | 2 | bolt action without a scope, 66 body / 92 head |\n"
            "| {icon: assets/wiki/weapons/frontier-hd.png} [[frontier-rifle|Frontier Rifle]] | 2 | lever action, 66 body / 92 head |"},
    {"slug": "bow", "field": "section", "h": "Tips", "old": "-  **The bow has to be fully drawn", "new": "- **The bow has to be fully drawn"},
    {"slug": "snubby", "field": "section", "h": "Tips",
     "old": "- **Don't empty the cyllinder at once** **(please rephrase it, I can't think of something else),** find a perfect balance between shots.\n"
            "- **Snubby is great for close range due to it's quick fire rate,** but falls off completely at mid range due to accuracy.",
     "new": "- **Pace the cylinder.** Five rounds go fast: leave a short gap between shots so each one lands.\n"
            "- **Stay close.** The quick fire rate wins up close, but the Snubby loses its accuracy at mid range."},
    {"slug": "revolver", "field": "section", "h": "Tips",
     "old": "- **The revolver has high recoil,** take your time between shots for better accuracy.\n-",
     "new": "- **The revolver has high recoil,** take your time between shots for better accuracy."},
]
json.dump({"edits": E}, open(sys.argv[1], "w", encoding="utf-8"), ensure_ascii=False, indent=1)
print(len(E), "edits")
