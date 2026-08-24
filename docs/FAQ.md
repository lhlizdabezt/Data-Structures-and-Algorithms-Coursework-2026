# Frequently Asked Questions

## Does this repository contain the lecturer's exam and slides?

No. They were inspected to verify course scope, but their authorship and redistribution rights are separate from the student's work. The public repository records their coverage without republishing the files.

## Are all nine foundation labs tested automatically?

They are compiled automatically. Their original interfaces are file-based or interactive, so the repository does not invent a single aggregate test count for them. Smart Campus Parking has a deterministic test runner with 24 cases.

## Does the web viewer run Dijkstra, Queue, Stack, or Hash Table logic in JavaScript?

No. The C++17 executable produces the versioned `demo.json` evidence. JavaScript renders and replays that evidence.

## Is Smart Campus Parking a deployed campus system?

No. It is an academic simulation. There is no evidence of production deployment, real cameras, physical sensors, or integration with university infrastructure.

## Why is sanitizer status not a pass?

The current Windows toolchain does not provide the required ASan/UBSan runtime. The repository reports `NOT_PROVIDED` instead of inferring success from ordinary tests or a historical run on another platform.

## Why are some PDFs in Vietnamese?

They are immutable copies of submitted academic reports. Repository-facing prose, captions, metadata, and custom visuals are English; the original-language reports remain unchanged to preserve submission fidelity.

## May I submit this code for my own class?

No. Use it to study implementation choices and verification practices. Copying it into an active assessment would violate academic-integrity expectations.
