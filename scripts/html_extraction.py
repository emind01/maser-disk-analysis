"""Extract cleaned ASCII CSVs from the publisher's HTML tables."""

import csv
import re
from pathlib import Path

from bs4 import BeautifulSoup

ROOT = Path(__file__).resolve().parents[1]
INPUT_DIR = ROOT / "data/deepshika_tables/html"
OUTPUT_DIR = ROOT / "data/raw_tables"

INVISIBLE_MATH = str.maketrans({"\u2060": None, "\u2061": " "})
HIDDEN_SPANS = 'span[aria-hidden="true"][style*="display: none"]'
SCRIPT_TAGS = {"msub": "_", "msup": "^"}
ANGLE_MARKS = {"∘": "°", "′": "′", "′′": "″"}
ASCII_EXPRESSIONS = {
    "M_⊙": "msun",
    "M\u0307": "m_dot",
    "m\u0307": "m_dot",
    "σ_∗": "sigma_star",
}
ASCII_SYMBOLS = str.maketrans({
    "α": "alpha",
    "Σ": "sigma",
    "σ": "sigma",
    "κ": "kappa",
    "⊙": "sun",
    "±": "+/-",
    "×": "x",
    "−": "-",
    "–": "-",
    "—": "--",
    "≤": "<=",
    "≥": ">=",
    "∗": "*",
    "°": " deg",
    "′": " arcmin",
    "″": " arcsec",
    "†": "dagger",
    "‡": "double_dagger",
    "§": "section",
    "‖": "double_bar",
    "¶": "pilcrow",
})


def render_script(marker, value):
    if re.fullmatch(r"\w+|[−-]\d+|[⊙∗]", value):
        return marker + value
    return f"{marker}({value})"


def render_math(node):
    if node.name in {"mi", "mn", "mo", "mtext"}:
        value = node.get_text().translate(INVISIBLE_MATH)
        return {"±": " ± ", "×": " × ", ",": ", "}.get(value, value)

    if node.name == "mspace":
        return " "

    parts = [render_math(child) for child in node.find_all(recursive=False)]
    if node.name in SCRIPT_TAGS:
        base, script = parts
        if node.name == "msup" and script in ANGLE_MARKS:
            return base + ANGLE_MARKS[script] + " "
        if node.name == "msup" and script in {"h", "m"} and base.isdecimal():
            return base + script + " "
        return base + render_script(SCRIPT_TAGS[node.name], script)

    if node.name == "msubsup":
        base, sub, sup = parts
        if (base, sub, sup) == ("", ".", "s"):
            # Sexagesimal seconds in the publisher's right ascension notation.
            return ".s"
        return base + render_script("_", sub) + render_script("^", sup)

    if node.name == "mover":
        base, accent = parts
        return base + "\u0307" if accent == "˙" else f"over({base}, {accent})"

    return "".join(parts)


def cell_text(cell):
    for hidden in cell.select(HIDDEN_SPANS):
        hidden.decompose()

    for formula in cell.select("mjx-container"):
        math = formula.select_one("math")
        if math is not None:
            formula.replace_with(render_math(math))

    for script in cell.select("sub, sup"):
        text = script.get_text(strip=True)
        if text != "," and not script.find_parent("a", class_="xref-fn"):
            marker = "_" if script.name == "sub" else "^"
            script.replace_with(render_script(marker, text))

    for footnote in cell.select("a.xref-fn"):
        footnote.insert_before(" ")

    value = " ".join(cell.get_text().translate(INVISIBLE_MATH).split())
    value = re.sub(r"(\d+)\.s(\d+)", r"\1.\2s", value)
    value = value.replace("( ", "(").replace(" )", ")").replace(" ,", ",")
    for expression, spelling in ASCII_EXPRESSIONS.items():
        value = value.replace(expression, spelling)
    return " ".join(value.translate(ASCII_SYMBOLS).split())


def write_csv(path, rows):
    for row_number, row in enumerate(rows, start=1):
        for column_number, value in enumerate(row, start=1):
            if not value.isascii():
                raise ValueError(
                    f"{path.name}, row {row_number}, column {column_number}: "
                    f"unmapped characters in {value!r}"
                )
    with path.open("w", newline="", encoding="ascii") as file:
        csv.writer(file).writerows(rows)
    print(path.relative_to(ROOT))


def row_values(row):
    values = []
    for cell in row.find_all(["th", "td"], recursive=False):
        span = int(cell.get("colspan", 1)) if row.parent.name == "thead" else 1
        values.extend([cell_text(cell)] * span)
    return values


def main():
    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)

    for html_path in sorted(INPUT_DIR.glob("table_*.html")):
        soup = BeautifulSoup(html_path.read_text(encoding="utf-8"), "html.parser")
        table = soup.select_one(".table-overflow table")
        if table is None:
            print(f"No table found: {html_path.name}")
            continue

        rows = [row_values(row) for row in table.select("thead tr, tbody tr")]
        write_csv(OUTPUT_DIR / html_path.with_suffix(".csv").name, rows)


if __name__ == "__main__":
    main()
