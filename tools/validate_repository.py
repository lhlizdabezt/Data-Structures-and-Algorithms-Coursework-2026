from __future__ import annotations

import hashlib
import json
import re
import sys
import xml.etree.ElementTree as ET
from pathlib import Path
from urllib.parse import unquote


ROOT = Path(__file__).resolve().parents[1]
TEXT_SUFFIXES = {
    ".c",
    ".cpp",
    ".h",
    ".hpp",
    ".html",
    ".css",
    ".js",
    ".json",
    ".md",
    ".ps1",
    ".py",
    ".svg",
    ".txt",
    ".typ",
    ".yml",
    ".yaml",
}
FORBIDDEN_SUFFIXES = {".exe", ".log", ".o", ".obj", ".pyc", ".pdb"}
PRIVATE_STUDENT_IDS = {
    "24207086",
    "24207108",
    "24207033",
    "24207067",
    "24207038",
    "24207025",
    "20207033",
}
MARKDOWN_LINK = re.compile(r"!?(?:\[[^\]]*\])\(([^)]+)\)")
SHA256_LINE = re.compile(r"^([0-9a-f]{64})  (.+)$")
REQUIRED_PUBLIC_FILES = {
    "docs/COURSE_MATERIALS_REGISTER.md",
    "reports/BaoCao_Tuan1_LuongHaiLong_22207056.pdf",
    "reports/BaoCao_Tuan1_LuongHaiLong_22207056.typ",
    "assets/lab-01-report-preview.png",
    "projects/smart-campus-parking/docs/Smart-Campus-Parking-Report.pdf",
    "projects/smart-campus-parking/docs/team-report/main.typ",
    "labs/advanced/Bai02_BatBuoc3_NangCao_LuongHaiLong_22207056/README.md",
    "labs/advanced/Bai02_BatBuoc3_NangCao_LuongHaiLong_22207056/data/input.txt",
    "labs/advanced/Bai02_BatBuoc3_NangCao_LuongHaiLong_22207056/src/bai02.c",
}


def tracked_files() -> list[Path]:
    return [
        path
        for path in ROOT.rglob("*")
        if path.is_file()
        and ".git" not in path.parts
        and ".build" not in path.parts
        and ".playwright-cli" not in path.parts
        and "build" not in path.parts
        and not any(part.startswith("build-") for part in path.parts)
        and "output" not in path.parts
        and "__pycache__" not in path.parts
    ]


def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8", errors="replace")


def validate_generated_files(files: list[Path], errors: list[str]) -> None:
    for path in files:
        if path.suffix.lower() in FORBIDDEN_SUFFIXES:
            errors.append(f"generated artifact is present: {path.relative_to(ROOT)}")


def validate_private_ids(files: list[Path], errors: list[str]) -> None:
    for path in files:
        if path == Path(__file__).resolve():
            continue
        if path.suffix.lower() not in TEXT_SUFFIXES:
            continue
        text = read_text(path)
        for student_id in PRIVATE_STUDENT_IDS:
            if student_id in text:
                errors.append(
                    f"withheld student identifier {student_id} appears in "
                    f"{path.relative_to(ROOT)}"
                )


def validate_markdown_links(files: list[Path], errors: list[str]) -> None:
    for path in files:
        if path.suffix.lower() != ".md":
            continue
        for raw_target in MARKDOWN_LINK.findall(read_text(path)):
            target = raw_target.strip().split("#", 1)[0]
            if not target or target.startswith(("http://", "https://", "mailto:", "tel:")):
                continue
            target = unquote(target.strip("<>"))
            resolved = (path.parent / target).resolve()
            try:
                resolved.relative_to(ROOT)
            except ValueError:
                errors.append(f"link escapes repository in {path.relative_to(ROOT)}: {raw_target}")
                continue
            if not resolved.exists():
                errors.append(f"broken local link in {path.relative_to(ROOT)}: {raw_target}")


def validate_svg_assets(files: list[Path], errors: list[str]) -> None:
    for path in files:
        if path.suffix.lower() != ".svg" or path.parent != ROOT / "assets":
            continue
        data = path.read_bytes()
        try:
            data.decode("ascii")
        except UnicodeDecodeError:
            errors.append(f"custom SVG is not ASCII-only: {path.relative_to(ROOT)}")
        text = data.decode("utf-8", errors="replace")
        if "<title" not in text or "<desc" not in text or 'role="img"' not in text:
            errors.append(f"custom SVG lacks accessible metadata: {path.relative_to(ROOT)}")
        try:
            root = ET.fromstring(text)
        except ET.ParseError as exc:
            errors.append(f"custom SVG is not valid XML: {path.relative_to(ROOT)}: {exc}")
            continue

        if path.name == "course-hero.svg":
            panels = [element for element in root.iter() if element.get("class") == "panel"]
            expected_transforms = [None, "translate(270 0)", "translate(540 0)", "translate(810 0)"]
            actual_transforms = [panel.get("transform") for panel in panels]
            if actual_transforms != expected_transforms:
                errors.append("course hero panel positions changed or are incomplete")

            style_text = "\n".join(
                element.text or ""
                for element in root.iter()
                if element.tag.rsplit("}", 1)[-1] == "style"
            )
            geometric_property = r"\b(?:transform(?:-origin)?|translate|rotate|scale|offset-(?:path|distance))\s*:"
            if re.search(geometric_property, style_text):
                errors.append("course hero panel animation must not alter geometry")
            animated_geometry = {"animateMotion", "animateTransform"}
            if any(element.tag.rsplit("}", 1)[-1] in animated_geometry for element in root.iter()):
                errors.append("course hero must not contain geometric animation")


def validate_artifact_checksums(errors: list[str]) -> None:
    manifest = ROOT / "docs" / "ARTIFACT_CHECKSUMS.sha256"
    if not manifest.exists():
        errors.append("artifact checksum manifest is missing")
        return

    entries: dict[str, str] = {}
    for line_number, line in enumerate(read_text(manifest).splitlines(), start=1):
        if not line.strip():
            continue
        match = SHA256_LINE.fullmatch(line)
        if match is None:
            errors.append(f"invalid checksum entry at {manifest.relative_to(ROOT)}:{line_number}")
            continue
        expected, relative_name = match.groups()
        entries[relative_name] = expected
        artifact = (ROOT / relative_name).resolve()
        try:
            artifact.relative_to(ROOT)
        except ValueError:
            errors.append(f"checksum path escapes repository: {relative_name}")
            continue
        if not artifact.is_file():
            errors.append(f"checksummed artifact is missing: {relative_name}")
            continue
        actual = hashlib.sha256(artifact.read_bytes()).hexdigest()
        if actual != expected:
            errors.append(f"checksum mismatch: {relative_name}")

    lab01_report = "reports/BaoCao_Tuan1_LuongHaiLong_22207056.pdf"
    if lab01_report not in entries:
        errors.append("Lab 01 report is missing from the checksum manifest")


def validate_public_materials(files: list[Path], errors: list[str]) -> None:
    present = {path.relative_to(ROOT).as_posix() for path in files}
    for relative_name in sorted(REQUIRED_PUBLIC_FILES - present):
        errors.append(f"required public material is missing: {relative_name}")

    lab02_input = ROOT / (
        "labs/advanced/Bai02_BatBuoc3_NangCao_LuongHaiLong_22207056/data/input.txt"
    )
    if lab02_input.is_file():
        fields = [line.split(";") for line in read_text(lab02_input).splitlines() if line]
        if len(fields) != 6 or any(len(row) != 4 for row in fields):
            errors.append("Lab 02 synthetic input must contain six four-field records")
        if any(not row[1].startswith("1000000") for row in fields):
            errors.append("Lab 02 synthetic input must use non-identifying sample IDs")


def validate_demo_evidence(errors: list[str]) -> None:
    evidence_file = ROOT / "projects" / "smart-campus-parking" / "web" / "data" / "demo.json"
    try:
        evidence = json.loads(read_text(evidence_file))
    except (OSError, json.JSONDecodeError) as exc:
        errors.append(f"demo evidence cannot be read: {exc}")
        return

    checks = {
        "schema version": evidence.get("schemaVersion") == "1.0.0",
        "21-event scenario": evidence.get("scenario", {}).get("eventCount") == 21,
        "17 graph nodes": evidence.get("graph", {}).get("nodeCount") == 17,
        "17 edge records": evidence.get("graph", {}).get("edgeRecordCount") == 17,
        "34 directed arcs": evidence.get("graph", {}).get("directedArcCount") == 34,
        "unit-test status PASS": evidence.get("verification", {}).get("unitTests", {}).get("status") == "PASS",
        "24 unit tests passed": evidence.get("verification", {}).get("unitTests", {}).get("passed") == 24,
        "zero unit tests failed": evidence.get("verification", {}).get("unitTests", {}).get("failed") == 0,
        "24 test cases recorded": len(evidence.get("verification", {}).get("unitTests", {}).get("cases", [])) == 24,
        "sanitizer status NOT_PROVIDED": evidence.get("verification", {}).get("sanitizer", {}).get("status") == "NOT_PROVIDED",
        "final invariant PASS": evidence.get("verification", {}).get("finalInvariant", {}).get("status") == "PASS",
    }
    for label, passed in checks.items():
        if not passed:
            errors.append(f"demo evidence check failed: {label}")

    team = evidence.get("project", {}).get("team", [])
    if len(team) != 1 or team[0].get("name") != "Group 08 project team":
        errors.append("demo evidence does not use the public team attribution")
    receipt_source = evidence.get("verification", {}).get("unitTests", {}).get("source", "")
    if "/" in receipt_source or "\\" in receipt_source:
        errors.append("demo evidence exposes a local receipt path")

    route_events = [
        event for event in evidence.get("events", [])
        if event.get("eventType") == "ROUTE_COMPARISON"
    ]
    if len(route_events) != 1:
        errors.append("demo evidence must contain one route-comparison event")
    else:
        output = route_events[0].get("output", {})
        if output.get("bfs", {}).get("totalWeightMeters") != 20:
            errors.append("demo evidence BFS route must remain 20 m")
        if output.get("dijkstra", {}).get("totalWeightMeters") != 10:
            errors.append("demo evidence Dijkstra route must remain 10 m")


def main() -> int:
    files = tracked_files()
    errors: list[str] = []
    validate_generated_files(files, errors)
    validate_private_ids(files, errors)
    validate_markdown_links(files, errors)
    validate_svg_assets(files, errors)
    validate_public_materials(files, errors)
    validate_artifact_checksums(errors)
    validate_demo_evidence(errors)

    if errors:
        print("Repository validation failed:")
        for error in errors:
            print(f"- {error}")
        return 1

    print(f"Repository validation passed: {len(files)} files checked.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
