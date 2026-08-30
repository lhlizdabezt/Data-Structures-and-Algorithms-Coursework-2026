# Source and Publication Policy

The original local course folder contains 965 files and several generations of the same submissions. A direct `git add .` would publish duplicates, generated binaries, private material, and files with unclear redistribution rights. This public repository therefore uses a documented curation rule.

## Audit snapshot

The publication audit covered the root folder and every subfolder on 2026-08-24.

| Local archive finding | Publication decision |
|---|---|
| 965 files; 122.67 MiB | Reviewed by type, ownership, duplication, and reproducibility |
| 147 byte-identical duplicate groups | Consolidated into one canonical copy where appropriate |
| 24 executables and 21 log files | Replaced by source builds and reproducible receipts |
| Lecturer exam, assignment, and slide material | Withheld because no redistribution permission was recorded |
| Other students' records, presentation notes, and team roster data | Withheld from the public edition |
| Private prompts, chat captures, and unrelated coursework | Kept outside repository scope |

No individual file exceeded GitHub's 100 MiB object limit, so Git LFS is not required for the curated edition.

## Included

- authored C and C++ laboratory solutions;
- sample data needed to reproduce program behavior;
- final personal reports and their available Typst source;
- Lab 02 C11 source with a synthetic replacement for the original peer-record input;
- one canonical Smart Campus Parking source tree;
- English documentation, visuals, build scripts, tests, and validation tools.

## Consolidated

- repeated report PDFs are represented by a final or consolidated edition;
- several byte-identical Smart Campus Parking packages are represented by one canonical tree;
- generated program outputs are reproduced by scripts instead of committed repeatedly.

The retained PDF artifacts are fingerprinted in [`ARTIFACT_CHECKSUMS.sha256`](ARTIFACT_CHECKSUMS.sha256) so reviewers can confirm byte-level integrity after cloning or downloading a release.

## Withheld from the public repository

- lecturer-authored exam review and assignment PDFs;
- eight lecturer/course lecture decks;
- the raw Smart Campus Parking presentation deck because its notes and attribution include other team members;
- raw Lab 02 report, archive, and input records because they contain other students' identifiers;
- another student's standalone submission folder;
- team rosters and other students' identifiers;
- unrelated Artificial Intelligence coursework and style-reference material;
- private prompts, message screenshots, editor settings, fonts without a license record;
- executables, logs, preview renders, caches, and stale duplicate packages.

These exclusions protect academic integrity, privacy, provenance, and repository clarity. They are not evidence that the local files were ignored during the audit.

[`COURSE_MATERIALS_REGISTER.md`](COURSE_MATERIALS_REGISTER.md) maps the requested course materials to their public status and gives a short reason for each decision.
