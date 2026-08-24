import { GraphView } from "./graph-view.js";
import { SimulatorView } from "./simulator-view.js?v=20260807-4";
import { TimelineView } from "./timeline-view.js";

const byId = (id) => document.getElementById(id);
const numberFormat = new Intl.NumberFormat("en-US");
const moneyFormat = new Intl.NumberFormat("en-US", {
  style: "currency",
  currency: "VND",
  maximumFractionDigits: 0,
});
const percentFormat = new Intl.NumberFormat("en-US", {
  style: "percent",
  maximumFractionDigits: 1,
});
const localDateTimeFormat = new Intl.DateTimeFormat("en-US", {
  dateStyle: "medium",
  timeStyle: "medium",
  hour12: false,
  timeZone: "Asia/Ho_Chi_Minh",
});
const utcDateTimeFormat = new Intl.DateTimeFormat("en-US", {
  dateStyle: "medium",
  timeStyle: "medium",
  hour12: false,
  timeZone: "UTC",
});
const unavailableText = "No data available";

function formatNumber(value) {
  return Number.isFinite(value) ? numberFormat.format(value) : unavailableText;
}

function formatMoney(value) {
  return Number.isFinite(value) ? moneyFormat.format(value) : unavailableText;
}

function formatPercent(value) {
  return Number.isFinite(value) ? percentFormat.format(value) : unavailableText;
}

function formatFixed(value, digits) {
  return Number.isFinite(value) ? value.toFixed(digits) : unavailableText;
}

function element(name, className, value) {
  const node = document.createElement(name);
  if (className) node.className = className;
  if (value !== undefined) node.textContent = value;
  return node;
}

function setText(id, value) {
  const target = byId(id);
  if (target) target.textContent = value ?? "-";
}

function requireEvidence(data) {
  const requiredArrays = [data?.graph?.nodes, data?.graph?.edges, data?.events];
  if (data?.schemaVersion !== "1.0.0") {
    throw new Error(`Unsupported schema: ${String(data?.schemaVersion ?? "missing")}`);
  }
  if (data?.generator?.language !== "C++17") {
    throw new Error("demo.json does not identify a C++17 generator.");
  }
  if (requiredArrays.some((value) => !Array.isArray(value))) {
    throw new Error("demo.json is missing graph.nodes, graph.edges, or events.");
  }
  if (data.events.length === 0) {
    throw new Error("demo.json contains no C++ events to replay.");
  }
  return data;
}

function timeText(value) {
  if (!value) return "No timestamp";
  if (Number.isFinite(value.epochSeconds)) {
    return `${localDateTimeFormat.format(new Date(value.epochSeconds * 1000))} (Asia/Ho_Chi_Minh)`;
  }
  if (typeof value.local === "string") return `${value.local} (${value.timezone ?? ""})`.trim();
  return String(value.epochSeconds ?? "-");
}

function compactValue(value) {
  if (value === null || value === undefined || value === "") return "-";
  if (typeof value === "boolean") return value ? "true" : "false";
  if (typeof value === "number") return numberFormat.format(value);
  if (typeof value === "string") return value;
  if (Array.isArray(value)) {
    if (value.length === 0) return "[]";
    if (value.every((item) => ["string", "number", "boolean"].includes(typeof item))) {
      return value.join(" → ");
    }
    return `${numberFormat.format(value.length)} items`;
  }
  if (typeof value === "object") {
    if (typeof value.local === "string" && "epochSeconds" in value) return timeText(value);
    if (Array.isArray(value.path)) return value.path.join(" → ");
    if (typeof value.cardId === "string" && typeof value.slotId === "string") {
      return `${value.cardId} · ${value.slotId || "HOLDING"}`;
    }
  }
  return "Evidence object";
}

function flattenEvidence(value, prefix = "", depth = 0, output = []) {
  if (output.length >= 10 || value === null || value === undefined) return output;
  if (typeof value !== "object" || Array.isArray(value)) {
    output.push([prefix || "value", compactValue(value)]);
    return output;
  }
  for (const [key, child] of Object.entries(value)) {
    if (output.length >= 10) break;
    const label = prefix ? `${prefix}.${key}` : key;
    if (child && typeof child === "object" && !Array.isArray(child) && depth < 1) {
      if (typeof child.local === "string" || Array.isArray(child.path)) {
        output.push([label, compactValue(child)]);
      } else {
        flattenEvidence(child, label, depth + 1, output);
      }
    } else {
      output.push([label, compactValue(child)]);
    }
  }
  return output;
}

function renderDefinitionList(container, pairs) {
  container.replaceChildren();
  const safePairs = pairs.length > 0 ? pairs : [["evidence", "No display fields"]];
  for (const [label, value] of safePairs) {
    const row = element("div");
    row.append(element("dt", "", label), element("dd", "", value));
    container.append(row);
  }
}

function statePairs(state) {
  const stats = state?.statistics ?? {};
  const invariant = typeof state?.invariants?.passed === "boolean"
    ? (state.invariants.passed ? "PASS" : "FAIL")
    : "NOT_PROVIDED";
  return [
    ["Free slots", formatNumber(stats.freeSlots)],
    ["Occupied slots", `${formatNumber(stats.occupiedSlots)} / ${formatNumber(stats.totalSlots)}`],
    ["Active sessions", formatNumber(stats.activeSessions)],
    ["Holding", formatNumber(stats.holdingVehicles)],
    ["Queue", formatNumber(stats.waitingVehicles)],
    ["Invariant", invariant],
  ];
}

function renderQueueState(container, state) {
  container.replaceChildren();
  const queues = Array.isArray(state?.waitingQueues) ? state.waitingQueues : [];
  for (const queue of queues) {
    const lane = element("section", "queue-lane");
    const header = element("header");
    const entries = Array.isArray(queue.frontToRear) ? queue.frontToRear : null;
    header.append(
      element("strong", "", `${queue.role} / ${queue.vehicleType}`),
      element("span", "", entries ? `${formatNumber(entries.length)} vehicles` : unavailableText),
    );
    const track = element("div", "queue-track");
    if (!entries) {
      track.append(element("span", "empty-evidence", "No Queue snapshot."));
    } else if (entries.length === 0) {
      track.append(element("span", "empty-evidence", "Empty"));
    } else {
      entries.forEach((request, index) => {
        const item = element("span", "queue-item");
        item.append(
          element("strong", "", `${index === 0 ? "FRONT · " : ""}${request.cardId}`),
          element("small", "", request.plate),
        );
        track.append(item);
      });
    }
    lane.append(header, track);
    container.append(lane);
  }
  if (queues.length === 0) container.append(element("p", "empty-evidence", "No Queue snapshot."));
}

function renderStackList(container, blockers) {
  container.replaceChildren();
  if (!Array.isArray(blockers)) {
    container.append(element("li", "empty-evidence", "No Stack snapshot."));
    return;
  }
  if (blockers.length === 0) {
    container.append(element("li", "empty-evidence", "Empty Stack"));
    return;
  }
  blockers.forEach((blocker, index) => {
    const prefix = index === 0 ? "TOP · " : "";
    container.append(element("li", "", `${prefix}${blocker.slotId} · ${blocker.cardId}`));
  });
}

function routeCandidates(event) {
  const candidates = [];
  const add = (label, route) => {
    if (route?.found && Array.isArray(route.path) && route.path.length > 1) {
      candidates.push({ label, path: route.path });
    }
  };
  add("BFS", event?.output?.bfs);
  add("Dijkstra", event?.output?.dijkstra);
  add(event?.output?.route?.algorithm ?? "Route", event?.output?.route);
  add(event?.output?.lecturerRoute?.algorithm ?? "Route", event?.output?.lecturerRoute);
  const admissions = event?.output?.automaticAdmissions;
  if (Array.isArray(admissions)) {
    admissions.forEach((admission, index) => add(`Admission ${index + 1}`, admission.route));
  }
  return candidates;
}

function renderSortList(container, history) {
  container.replaceChildren();
  if (!Array.isArray(history) || history.length === 0) {
    container.append(element("li", "empty-evidence", "No history entries."));
    return;
  }
  history.forEach((entry, index) => {
    const item = element("li");
    item.append(
      element("strong", "", `${String(index + 1).padStart(2, "0")} · ${entry.cardId || "SYSTEM"} · ${formatMoney(entry.feeVnd)}`),
      element("small", "", `${entry.event} · id=${entry.id}`),
    );
    container.append(item);
  });
}

function setVerificationStatus(id, status) {
  const target = byId(id);
  target.textContent = status ?? "NOT_PROVIDED";
  target.dataset.status = status ?? "NOT_PROVIDED";
}

class EvidenceApp {
  constructor(data) {
    this.data = data;
    this.currentEventIndex = 0;
    this.currentStackIndex = 0;
    this.routeMode = "event";
    this.viewMode = "simulation";
    this.playTimer = null;
    this.graphView = new GraphView(byId("graph-stage"), data.graph);
    this.simulatorView = new SimulatorView(byId("simulation-stage"), data);
    this.timelineView = new TimelineView(
      byId("event-timeline"),
      data.events,
      (index) => this.selectEvent(index),
    );
    this.bindControls();
    this.renderStaticEvidence();
    this.selectEvent(0);
    this.selectStackStep(0);
  }

  bindControls() {
    byId("event-reset").addEventListener("click", () => {
      this.pause();
      this.selectEvent(0);
    });
    byId("event-previous").addEventListener("click", () => {
      this.pause();
      this.selectEvent(this.currentEventIndex - 1);
    });
    byId("event-next").addEventListener("click", () => {
      this.pause();
      this.selectEvent(this.currentEventIndex + 1);
    });
    byId("event-play").addEventListener("click", () => this.play());
    byId("event-pause").addEventListener("click", () => this.pause());
    byId("event-range").addEventListener("input", (event) => {
      this.pause();
      this.selectEvent(Number(event.currentTarget.value));
    });

    const routeButtons = {
      event: byId("show-event-route"),
      bfs: byId("show-bfs"),
      dijkstra: byId("show-dijkstra"),
    };
    Object.entries(routeButtons).forEach(([mode, button]) => {
      button.addEventListener("click", () => {
        this.routeMode = mode;
        Object.entries(routeButtons).forEach(([key, candidate]) => {
          candidate.setAttribute("aria-pressed", String(key === mode));
        });
        this.renderGraph();
      });
    });

    const viewButtons = {
      simulation: byId("show-simulation"),
      algorithm: byId("show-algorithm"),
    };
    Object.entries(viewButtons).forEach(([mode, button]) => {
      button.addEventListener("click", () => {
        this.viewMode = mode;
        Object.entries(viewButtons).forEach(([key, candidate]) => {
          candidate.setAttribute("aria-pressed", String(key === mode));
        });
        document.querySelectorAll("[data-view-pane]").forEach((pane) => {
          pane.hidden = pane.dataset.viewPane !== mode;
        });
        if (mode === "algorithm") this.renderGraph();
      });
    });

    byId("stack-reset").addEventListener("click", () => this.selectStackStep(0));
    byId("stack-previous").addEventListener("click", () => this.selectStackStep(this.currentStackIndex - 1));
    byId("stack-next").addEventListener("click", () => this.selectStackStep(this.currentStackIndex + 1));

    document.addEventListener("keydown", (event) => {
      if (event.target.closest("input, button, a, summary")) return;
      if (event.key === "ArrowLeft") {
        event.preventDefault();
        this.pause();
        this.selectEvent(this.currentEventIndex - 1);
      } else if (event.key === "ArrowRight") {
        event.preventDefault();
        this.pause();
        this.selectEvent(this.currentEventIndex + 1);
      } else if (event.key === " ") {
        event.preventDefault();
        if (this.playTimer) this.pause();
        else this.play();
      }
    });
  }

  renderStaticEvidence() {
    const { data } = this;
    const finalStats = data.business.finalState.statistics;
    const tests = data.verification.unitTests;
    setText("course-line", `${data.project.course} · Class ${data.project.class}`);
    setText("project-title", data.project.title);
    setText("project-context", `${data.project.institution} · Lecturer ${data.project.lecturer}`);
    setText("schema-version", data.schemaVersion);
    setText("generator-language", `${data.generator.language} · ${data.generator.mode}`);
    setText("scenario-id", data.scenario.id);
    setText("generated-at", `${utcDateTimeFormat.format(new Date(data.generatedAt.epochSeconds * 1000))} UTC`);
    setText("metric-nodes", formatNumber(data.graph.nodeCount));
    setText("metric-edges", formatNumber(data.graph.edgeRecordCount));
    setText("metric-events", formatNumber(data.events.length));
    setText("metric-occupancy", `${formatNumber(finalStats.occupiedSlots)} / ${formatNumber(finalStats.totalSlots)}`);
    const testTotal = Number.isFinite(tests.passed) && Number.isFinite(tests.failed)
      ? tests.passed + tests.failed
      : undefined;
    setText("metric-tests", tests.status === "NOT_PROVIDED" ? "Not provided" : `${formatNumber(tests.passed)} / ${formatNumber(testTotal)}`);

    const pipeline = byId("architecture-pipeline");
    pipeline.replaceChildren();
    data.architecture.pipeline.forEach((step) => pipeline.append(element("li", "", step)));

    const comparison = data.algorithms.routeComparison;
    setText("bfs-path", comparison.bfs.path.join(" → "));
    setText("bfs-edges", formatNumber(comparison.bfs.edgeCount));
    setText("bfs-weight", `${formatNumber(comparison.bfs.totalWeightMeters)} m`);
    setText("dijkstra-path", comparison.dijkstra.path.join(" → "));
    setText("dijkstra-edges", formatNumber(comparison.dijkstra.edgeCount));
    setText("dijkstra-weight", `${formatNumber(comparison.dijkstra.totalWeightMeters)} m`);

    const fuzzy = data.algorithms.fuzzySearch;
    setText("fuzzy-query", `${fuzzy.rawQuery} → ${fuzzy.normalizedQuery}`);
    const fuzzyResults = byId("fuzzy-results");
    fuzzyResults.replaceChildren();
    const header = element("div", "data-row");
    header.dataset.header = "true";
    header.setAttribute("role", "row");
    const headerCells = ["Rank", "License plate / card / slot", "Distance"].map((label) => {
      const cell = element("span", "", label);
      cell.setAttribute("role", "columnheader");
      return cell;
    });
    header.append(...headerCells);
    fuzzyResults.append(header);
    fuzzy.matches.forEach((match) => {
      const row = element("div", "data-row");
      row.setAttribute("role", "row");
      const identity = element("span");
      identity.setAttribute("role", "cell");
      identity.append(element("strong", "", match.plate), document.createTextNode(` · ${match.cardId} · ${match.slotId || "HOLDING"}`));
      const rank = element("span", "", formatNumber(match.rank));
      rank.setAttribute("role", "cell");
      const distance = element("span", "", `d=${formatNumber(match.editDistance)} · ${formatPercent(match.similarity)}`);
      distance.setAttribute("role", "cell");
      row.append(
        rank,
        identity,
        distance,
      );
      fuzzyResults.append(row);
    });

    const sorting = data.algorithms.mergeSort;
    setText("sort-criterion", sorting.criterion);
    setText("sort-complexity", `${sorting.timeComplexity} · memory ${sorting.auxiliarySpace}`);
    renderSortList(byId("sort-before"), sorting.before);
    renderSortList(byId("sort-after"), sorting.after);

    setText("verification-label", data.verification.label);
    setVerificationStatus("build-status", data.verification.build.status);
    setText("build-basis", data.verification.build.basis);
    setVerificationStatus("test-status", tests.status);
    const testPairs = tests.status === "NOT_PROVIDED"
      ? [["Receipt", "None"]]
      : [["PASS", formatNumber(tests.passed)], ["FAIL", formatNumber(tests.failed)]];
    renderDefinitionList(byId("test-counts"), testPairs);
    setVerificationStatus("sanitizer-status", data.verification.sanitizer.status);
    setText("sanitizer-reason", data.verification.sanitizer.reason ?? `Receipt: ${data.verification.sanitizer.source}`);
    setVerificationStatus("invariant-status", data.verification.finalInvariant.status);
    const violations = data.verification.finalInvariant.violations;
    setText("invariant-detail", !Array.isArray(violations)
      ? unavailableText
      : (violations.length === 0 ? "C++ reported no violations." : violations.join("; ")));
    const testList = byId("test-case-list");
    testList.replaceChildren();
    if (Array.isArray(tests.cases)) {
      tests.cases.forEach((testCase) => {
        const item = element("li", "", `${testCase.name} - ${testCase.status}`);
        item.dataset.status = testCase.status;
        testList.append(item);
      });
    } else {
      testList.append(element("li", "", "No test cases in the receipt."));
    }

    setText("team-context", `${data.project.course} · ${data.project.class} · ${data.project.lecturer}`);
    const team = byId("team-list");
    team.replaceChildren();
    data.project.team.forEach((member) => {
      const item = element("li");
      const copy = element("span", "member-copy");
      copy.append(element("strong", "", member.name), element("small", "", `${member.studentId} · ${member.role}`));
      item.append(element("span", "member-index", String(member.order).padStart(2, "0")), copy);
      team.append(item);
    });

    const range = byId("event-range");
    range.max = String(data.events.length - 1);
    setText("event-total", numberFormat.format(data.events.length));
  }

  selectEvent(index) {
    const lastIndex = this.data.events.length - 1;
    this.currentEventIndex = Math.max(0, Math.min(index, lastIndex));
    const event = this.data.events[this.currentEventIndex];
    this.timelineView.select(this.currentEventIndex);
    byId("event-range").value = String(this.currentEventIndex);
    byId("event-range").setAttribute(
      "aria-valuetext",
      `Event ${this.currentEventIndex + 1} of ${this.data.events.length}: ${event.title}`,
    );
    setText("event-position", numberFormat.format(this.currentEventIndex + 1));
    setText("current-event-type", `${event.eventType} · logicalStep ${event.logicalStep}`);
    setText("current-event-title", event.title);
    setText("current-event-time", timeText(event.timestamp));
    setText("current-event-description", event.description);
    renderDefinitionList(byId("event-input"), flattenEvidence(event.input));
    renderDefinitionList(byId("event-output"), flattenEvidence(event.output));

    const entities = byId("affected-entities");
    entities.replaceChildren();
    const affected = event.affectedEntities.filter((value) => value);
    if (affected.length === 0) entities.append(element("li", "", "No entities declared."));
    else affected.forEach((value) => entities.append(element("li", "", value)));

    renderDefinitionList(byId("before-state"), statePairs(event.beforeState));
    renderDefinitionList(byId("after-state"), statePairs(event.afterState));
    const beforeHash = event.beforeState?.hashTables?.sessionsByCard;
    const afterHash = event.afterState?.hashTables?.sessionsByCard;
    renderDefinitionList(byId("hash-state"), [
      ["Entries", `${formatNumber(beforeHash?.entryCount)} → ${formatNumber(afterHash?.entryCount)}`],
      ["Buckets", `${formatNumber(beforeHash?.bucketCount)} → ${formatNumber(afterHash?.bucketCount)}`],
      ["Load factor", `${formatFixed(beforeHash?.loadFactor, 3)} → ${formatFixed(afterHash?.loadFactor, 3)}`],
    ]);
    renderQueueState(byId("queue-before"), event.beforeState);
    renderQueueState(byId("queue-after"), event.afterState);
    this.renderPhaseTrack(event.eventType);
    this.renderGraph();
    this.simulatorView.update(event, this.currentEventIndex);

    byId("event-previous").disabled = this.currentEventIndex === 0;
    byId("event-next").disabled = this.currentEventIndex === lastIndex;
  }

  renderPhaseTrack(eventType) {
    const active = new Set();
    if (["CHECK_IN", "CHECK_OUT", "RELOCATION_COMMIT"].includes(eventType)) {
      ["validate", "route", "decide", "commit"].forEach((phase) => active.add(phase));
    } else if (eventType === "ROUTE_COMPARISON") active.add("route");
    else if (eventType.startsWith("STACK_") || eventType === "RELOCATION_PLAN") active.add("decide");
    else active.add("validate");
    document.querySelectorAll(".phase-track li").forEach((item) => {
      item.classList.toggle("is-active", active.has(item.dataset.phase));
    });
  }

  renderGraph() {
    const event = this.data.events[this.currentEventIndex];
    let routes;
    if (this.routeMode === "bfs") {
      routes = [{ label: "BFS", path: this.data.algorithms.routeComparison.bfs.path }];
    } else if (this.routeMode === "dijkstra") {
      routes = [{ label: "Dijkstra", path: this.data.algorithms.routeComparison.dijkstra.path }];
    } else {
      routes = routeCandidates(event);
    }
    this.graphView.update(routes, event.afterState);
    const routeText = routes.length === 0
      ? "This event returns no route. The graph still shows the post-event snapshot."
      : routes.map((route) => `${route.label}: ${route.path.join(" → ")}`).join(" · ");
    setText("graph-caption", routeText);
  }

  selectStackStep(index) {
    const steps = this.data.structures.relocationStack.steps;
    if (!Array.isArray(steps) || steps.length === 0) {
      setText("stack-position", "0 / 0");
      setText("stack-operation", "No Stack evidence.");
      renderStackList(byId("stack-before"), []);
      renderStackList(byId("stack-after"), []);
      return;
    }
    this.currentStackIndex = Math.max(0, Math.min(index, steps.length - 1));
    const step = steps[this.currentStackIndex];
    setText("stack-position", `${this.currentStackIndex + 1} / ${steps.length}`);
    setText("stack-operation", `${step.operation} ${step.operand.slotId} · ${step.operand.cardId}`);
    renderStackList(byId("stack-before"), step.beforeTopToBottom);
    renderStackList(byId("stack-after"), step.afterTopToBottom);
    byId("stack-previous").disabled = this.currentStackIndex === 0;
    byId("stack-next").disabled = this.currentStackIndex === steps.length - 1;
  }

  play() {
    if (this.playTimer) return;
    if (this.currentEventIndex === this.data.events.length - 1) this.selectEvent(0);
    byId("event-play").disabled = true;
    byId("event-pause").disabled = false;
    document.documentElement.classList.add("is-replaying");
    document.querySelector("#simulation-stage svg")?.unpauseAnimations?.();
    const tick = () => {
      if (this.currentEventIndex >= this.data.events.length - 1) {
        this.pause();
        return;
      }
      this.selectEvent(this.currentEventIndex + 1);
      this.playTimer = window.setTimeout(tick, 1400);
    };
    this.playTimer = window.setTimeout(tick, 700);
  }

  pause() {
    if (this.playTimer) window.clearTimeout(this.playTimer);
    this.playTimer = null;
    document.documentElement.classList.remove("is-replaying");
    document.querySelector("#simulation-stage svg")?.pauseAnimations?.();
    byId("event-play").disabled = false;
    byId("event-pause").disabled = true;
  }
}

async function start() {
  const sourceIndicator = byId("source-indicator");
  const appRoot = byId("app-shell");
  try {
    const response = await fetch("./data/demo.json", {
      cache: "no-store",
      headers: { Accept: "application/json" },
    });
    if (!response.ok) throw new Error(`HTTP ${response.status} while reading demo.json.`);
    const data = requireEvidence(await response.json());
    new EvidenceApp(data);
    appRoot.setAttribute("aria-busy", "false");
    sourceIndicator.dataset.state = "ready";
    sourceIndicator.textContent = `${data.verification.label} · ${utcDateTimeFormat.format(new Date(data.generatedAt.epochSeconds * 1000))} UTC`;
    byId("event-pause").disabled = true;
  } catch (error) {
    appRoot.hidden = true;
    appRoot.setAttribute("aria-busy", "false");
    byId("load-error").hidden = false;
    byId("load-error-message").textContent = error instanceof Error ? error.message : String(error);
    sourceIndicator.dataset.state = "error";
    sourceIndicator.textContent = "Unable to load demo.json";
  }
}

start();
