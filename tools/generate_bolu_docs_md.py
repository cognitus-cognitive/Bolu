#!/usr/bin/env python3
"""
Generate GitHub-ready Markdown Class Reference for Bólú Engine (docs/classes/).

Reads XML class documentation from:
  - doc/classes/*.xml
  - modules/*/doc_classes/*.xml
  - platform/*/doc_classes/*.xml

Outputs:
  - docs/classes/class_<name.lower()>.md  (matches ScriptEditor::goto_help -> class_%s.md)
  - docs/classes/README.md                (alphabetical class reference index)
"""

import re
import xml.etree.ElementTree as ET
from pathlib import Path
from typing import Dict, List, Set

REPO_ROOT = Path(__file__).resolve().parent.parent
OUT_DIR = REPO_ROOT / "docs" / "classes"


def collect_xml_files() -> List[Path]:
    files: List[Path] = []
    for pattern in ("doc/classes/*.xml", "modules/*/doc_classes/*.xml", "platform/*/doc_classes/*.xml"):
        files.extend(sorted(REPO_ROOT.glob(pattern)))
    return files


def clean_bbcode(text: str, all_classes: Set[str]) -> str:
    if not text:
        return ""
    s = text.strip()

    # Replace codeblock/gdscript/csharp blocks cleanly
    s = re.sub(r"\[codeblocks?\](.*?)\[/codeblocks?\]", lambda m: "\n" + m.group(1).strip() + "\n", s, flags=re.DOTALL)
    s = re.sub(r"\[gdscript\](.*?)\[/gdscript\]", lambda m: "\n```gdscript\n" + m.group(1).strip() + "\n```\n", s, flags=re.DOTALL)
    s = re.sub(r"\[csharp\](.*?)\[/csharp\]", lambda m: "\n```csharp\n" + m.group(1).strip() + "\n```\n", s, flags=re.DOTALL)
    s = re.sub(r"\[codeblock(?:\s+[^\]]*)?\](.*?)\[/codeblock\]", lambda m: "\n```gdscript\n" + m.group(1).strip() + "\n```\n", s, flags=re.DOTALL)

    # Inline formatting
    s = re.sub(r"\[code\](.*?)\[/code\]", r"`\1`", s, flags=re.DOTALL)
    s = re.sub(r"\[b\](.*?)\[/b\]", r"**\1**", s, flags=re.DOTALL)
    s = re.sub(r"\[i\](.*?)\[/i\]", r"*\1*", s, flags=re.DOTALL)
    s = re.sub(r"\[kbd\](.*?)\[/kbd\]", r"`\1`", s, flags=re.DOTALL)
    s = re.sub(r"\[url=([^\]]+)\](.*?)\[/url\]", r"[\2](\1)", s, flags=re.DOTALL)
    s = re.sub(r"\[url\](.*?)\[/url\]", r"<\1>", s, flags=re.DOTALL)

    # Cross-references
    s = re.sub(r"\[(?:method|member|param|constant|signal|enum|annotation|theme_item)\s+([^\]]+)\]", r"`\1`", s)

    def repl_class_ref(m: re.Match) -> str:
        name = m.group(1)
        if name in all_classes:
            return f"[{name}](class_{name.lower()}.md)"
        return f"`{name}`"

    s = re.sub(r"\[([A-Za-z0-9_@]+)\]", repl_class_ref, s)

    # Replace prose references to Godot / godotengine.org
    s = s.replace("$DOCS_URL", "https://github.com/cognitus-cognitive/Bolu/tree/main/docs")
    s = re.sub(r"https?://docs\.godotengine\.org[^\s\)\]]*", "https://github.com/cognitus-cognitive/Bolu/tree/main/docs/classes", s)
    s = re.sub(r"\bGodot Engine\b", "Bolu Engine", s)
    s = re.sub(r"\bGodot\b", "Bolu", s)

    # Collapse excessive blank lines
    s = re.sub(r"\n{3,}", "\n\n", s)
    return s.strip()


def esc_table(text: str) -> str:
    return text.replace("|", "\\|").replace("\n", " ").strip()


def format_method_sig(el: ET.Element) -> str:
    name = el.attrib.get("name", "")
    qualifiers = el.attrib.get("qualifiers", "")
    params = []
    for p in el.findall("param"):
        pname = p.attrib.get("name", "")
        ptype = p.attrib.get("type", "Variant")
        pdef = p.attrib.get("default")
        part = f"{pname}: {ptype}"
        if pdef is not None:
            part += f" = {pdef}"
        params.append(part)
    sig = f"{name}({', '.join(params)})"
    if qualifiers:
        sig += f" {qualifiers}"
    return sig


def render_class_md(xml_path: Path, all_classes: Set[str]) -> tuple[str, str, str]:
    tree = ET.parse(xml_path)
    root = tree.getroot()
    cls_name = root.attrib.get("name", xml_path.stem)
    inherits = root.attrib.get("inherits", "")

    brief = clean_bbcode(root.findtext("brief_description") or "", all_classes)
    desc = clean_bbcode(root.findtext("description") or "", all_classes)

    lines: List[str] = [
        f"# {cls_name}",
        "",
        "> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)",
        "",
    ]

    if inherits:
        inh_link = f"[{inherits}](class_{inherits.lower()}.md)" if inherits in all_classes else f"`{inherits}`"
        lines.append(f"**Inherits:** {inh_link}")
        lines.append("")

    if brief:
        lines.append(f"**{brief}**")
        lines.append("")

    if desc:
        lines.append("## Description")
        lines.append("")
        lines.append(desc)
        lines.append("")

    # Properties (members)
    members_el = root.find("members")
    members = members_el.findall("member") if members_el is not None else []
    if members:
        lines.append("## Properties")
        lines.append("")
        lines.append("| Type | Property | Default |")
        lines.append("| :--- | :--- | :--- |")
        for m in members:
            mtype = m.attrib.get("type", "")
            mname = m.attrib.get("name", "")
            mdef = m.attrib.get("default", "—")
            tlink = f"[{mtype}](class_{mtype.lower()}.md)" if mtype in all_classes else f"`{mtype}`"
            lines.append(f"| {tlink} | `{esc_table(mname)}` | `{esc_table(mdef)}` |")
        lines.append("")

    # Methods
    methods_el = root.find("methods")
    methods = methods_el.findall("method") if methods_el is not None else []
    if methods:
        lines.append("## Methods")
        lines.append("")
        lines.append("| Return | Signature |")
        lines.append("| :--- | :--- |")
        for m in methods:
            ret_el = m.find("return")
            rtype = ret_el.attrib.get("type", "void") if ret_el is not None else "void"
            rlink = f"[{rtype}](class_{rtype.lower()}.md)" if rtype in all_classes else f"`{rtype}`"
            sig = format_method_sig(m)
            lines.append(f"| {rlink} | `{esc_table(sig)}` |")
        lines.append("")

    # Signals
    signals_el = root.find("signals")
    signals = signals_el.findall("signal") if signals_el is not None else []
    if signals:
        lines.append("## Signals")
        lines.append("")
        for s in signals:
            sname = s.attrib.get("name", "")
            sparams = ", ".join(f"{p.attrib.get('name','')}: {p.attrib.get('type','Variant')}" for p in s.findall("param"))
            sdesc = clean_bbcode(s.findtext("description") or "", all_classes)
            lines.append(f"- **`{sname}({sparams})`**" + (f" — {sdesc}" if sdesc else ""))
        lines.append("")

    # Constants / Enums
    consts_el = root.find("constants")
    consts = consts_el.findall("constant") if consts_el is not None else []
    if consts:
        lines.append("## Enumerations & Constants")
        lines.append("")
        for c in consts[:120]:
            cname = c.attrib.get("name", "")
            cval = c.attrib.get("value", "")
            cenum = c.attrib.get("enum", "")
            cdesc = clean_bbcode(c.findtext(".") or "", all_classes)
            prefix = f"[{cenum}] " if cenum else ""
            lines.append(f"- {prefix}`{cname} = {cval}`" + (f" — {cdesc}" if cdesc else ""))
        lines.append("")

    # Property Descriptions (concise)
    if members:
        lines.append("## Property Descriptions")
        lines.append("")
        for m in members:
            mname = m.attrib.get("name", "")
            mtype = m.attrib.get("type", "")
            mdesc = clean_bbcode(m.text or "", all_classes)
            if mdesc:
                lines.append(f"### `{mname}` (`{mtype}`)")
                lines.append("")
                lines.append(mdesc)
                lines.append("")

    # Method Descriptions (concise)
    if methods:
        lines.append("## Method Descriptions")
        lines.append("")
        for m in methods:
            sig = format_method_sig(m)
            mdesc = clean_bbcode(m.findtext("description") or "", all_classes)
            if mdesc:
                lines.append(f"### `{sig}`")
                lines.append("")
                lines.append(mdesc)
                lines.append("")

    return cls_name, brief, "\n".join(lines).rstrip() + "\n"


def main() -> None:
    xml_files = collect_xml_files()
    all_classes: Set[str] = set()
    parsed_roots: Dict[Path, str] = {}

    for xf in xml_files:
        try:
            root = ET.parse(xf).getroot()
            cname = root.attrib.get("name", xf.stem)
            all_classes.add(cname)
            parsed_roots[xf] = cname
        except ET.ParseError:
            continue

    OUT_DIR.mkdir(parents=True, exist_ok=True)
    index_entries: List[tuple[str, str, str]] = []

    for xf in xml_files:
        if xf not in parsed_roots:
            continue
        cls_name, brief, md_text = render_class_md(xf, all_classes)
        fname = f"class_{cls_name.lower()}.md"
        (OUT_DIR / fname).write_text(md_text, encoding="utf-8")
        index_entries.append((cls_name, fname, brief))

    index_entries.sort(key=lambda item: item[0].lower())
    idx_lines = [
        "# Bólú Engine — Class Reference",
        "",
        "Complete API reference hosted directly on [cognitus-cognitive/Bolu](https://github.com/cognitus-cognitive/Bolu) (`AXIM-OS Exclusive`).",
        "",
        f"Total documented classes: **{len(index_entries)}**",
        "",
        "| Class | Description |",
        "| :--- | :--- |",
    ]
    for cls_name, fname, brief in index_entries:
        idx_lines.append(f"| [{cls_name}]({fname}) | {esc_table(brief)} |")

    (OUT_DIR / "README.md").write_text("\n".join(idx_lines) + "\n", encoding="utf-8")
    print(f"Generated {len(index_entries)} class reference Markdown files in {OUT_DIR}")


if __name__ == "__main__":
    main()
