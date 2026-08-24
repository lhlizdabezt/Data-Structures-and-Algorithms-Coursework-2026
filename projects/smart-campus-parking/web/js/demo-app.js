import { SimulatorView } from "./simulator-view.js?v=20260807-4";
import { GraphView } from "./graph-view.js?v=20260807-3";

const byId = (id) => document.getElementById(id);
const numberFormat = new Intl.NumberFormat("en-US");
const dateTimeFormat = new Intl.DateTimeFormat("en-US", {
  dateStyle: "medium",
  timeStyle: "medium",
  hour12: false,
  timeZone: "Asia/Ho_Chi_Minh",
});

const SCENARIOS = {
  route: {
    name: "INITIALIZATION & ROUTING",
    summary: "Initialize the graph and compare BFS with Dijkstra using C++ results.",
    events: [0],
    defaultView: "graph",
  },
  "lecturer-checkin": {
    name: "LECTURER CHECK-IN",
    summary: "Two lecturer check-ins receive slots and Dijkstra routes.",
    events: [1, 2],
    defaultView: "graph",
  },
  "student-checkin": {
    name: "STUDENT CHECK-IN",
    summary: "Three valid student check-ins receive slots in the correct zone.",
    events: [3, 4, 5],
    defaultView: "graph",
  },
  overflow: {
    name: "OVERFLOW & QUEUE",
    summary: "Two vehicles use overflow slots; one enters the FIFO Queue when compatible slots run out.",
    events: [6, 7, 8],
    defaultView: "graph",
  },
  "lookup-plan": {
    name: "HASH & MIN-HEAP",
    summary: "The Hash Table locates a vehicle; the Min-Heap selects the relocation target.",
    events: [9, 10],
    defaultView: "simulator",
  },
  relocation: {
    name: "STACK RELOCATION",
    summary: "The Stack records PUSH/POP operations in LIFO order before relocation commits.",
    events: [11, 12, 13, 14, 15],
    defaultView: "simulator",
  },
  "fuzzy-checkout": {
    name: "OCR & CHECK-OUT",
    summary: "Levenshtein top three, two check-outs, fees, and automatic waiting-vehicle admission.",
    events: [16, 17, 18],
    defaultView: "graph",
  },
  verification: {
    name: "SORTING & VERIFICATION",
    summary: "Merge Sort orders the history before the final scenario invariant check.",
    events: [19, 20],
    defaultView: "simulator",
  },
};

const EXPECTED_EVENT_TYPES = [
  "ROUTE_COMPARISON",
  "CHECK_IN", "CHECK_IN", "CHECK_IN", "CHECK_IN", "CHECK_IN", "CHECK_IN", "CHECK_IN", "CHECK_IN",
  "HASH_LOOKUP", "RELOCATION_PLAN", "STACK_PUSH", "STACK_PUSH", "STACK_POP", "STACK_POP", "RELOCATION_COMMIT",
  "FUZZY_SEARCH", "CHECK_OUT", "CHECK_OUT", "MERGE_SORT", "INVARIANT_CHECK",
];

function setText(id, value) {
  const target = byId(id);
  if (target) target.textContent = value ?? "-";
}

function requireEvidence(data) {
  if (data?.schemaVersion !== "1.0.0") throw new Error("Unsupported demo.json schema.");
  if (data?.generator?.language !== "C++17") throw new Error("demo.json does not identify a C++17 generator.");
  if (!Array.isArray(data?.events) || data.events.length !== 21) throw new Error("demo.json must contain exactly 21 C++ events.");
  const mappedIndexes = Object.values(SCENARIOS).flatMap((scenario) => scenario.events);
  if (mappedIndexes.length !== 21 || new Set(mappedIndexes).size !== 21 || !mappedIndexes.every((index) => index >= 0 && index < 21)) {
    throw new Error("The eight presentation stages do not cover exactly 21 events.");
  }
  data.events.forEach((event, index) => {
    if (event.sequence !== index + 1 || event.eventType !== EXPECTED_EVENT_TYPES[index]) {
      throw new Error(`Event ${index + 1} does not match the verified sequence or scenario.`);
    }
  });
  return data;
}

function timeText(timestamp) {
  if (Number.isFinite(timestamp?.epochSeconds)) {
    return `${dateTimeFormat.format(new Date(timestamp.epochSeconds * 1000))} · Asia/Ho_Chi_Minh`;
  }
  return timestamp?.local ?? "No timestamp";
}

function compactValue(value) {
  if (value === null || value === undefined || value === "") return "-";
  if (typeof value === "boolean") return value ? "true" : "false";
  if (typeof value === "number") return numberFormat.format(value);
  if (typeof value === "string") return value;
  if (Array.isArray(value)) {
    if (value.length === 0) return "[]";
    if (value.every((item) => ["string", "number", "boolean"].includes(typeof item))) return value.join(" → ");
    return `${value.length} items`;
  }
  if (Array.isArray(value?.path)) return value.path.join(" → ");
  if (typeof value?.local === "string") return value.local;
  if (typeof value?.cardId === "string") return `${value.cardId}${value.slotId ? ` · ${value.slotId}` : ""}`;
  return "C++ evidence object";
}

function flatten(value, prefix = "", depth = 0, output = []) {
  if (output.length >= 12 || value === null || value === undefined) return output;
  if (typeof value !== "object" || Array.isArray(value)) {
    output.push([prefix || "value", compactValue(value)]);
    return output;
  }
  Object.entries(value).forEach(([key, child]) => {
    if (output.length >= 12) return;
    const label = prefix ? `${prefix}.${key}` : key;
    if (child && typeof child === "object" && !Array.isArray(child) && depth < 1 && !Array.isArray(child.path) && typeof child.local !== "string") {
      flatten(child, label, depth + 1, output);
    } else {
      output.push([label, compactValue(child)]);
    }
  });
  return output;
}

function renderDefinitionList(container, pairs) {
  container.replaceChildren();
  const rows = pairs.length ? pairs : [["evidence", "No display fields"]];
  rows.forEach(([label, value]) => {
    const row = document.createElement("div");
    const term = document.createElement("dt");
    const definition = document.createElement("dd");
    term.textContent = label;
    definition.textContent = value;
    row.append(term, definition);
    container.append(row);
  });
}

function eventRoutes(event) {
  const output = event?.output ?? {};
  const candidates = [output.route, output.lecturerRoute, output.dijkstra, output.bfs];
  if (Array.isArray(output.automaticAdmissions)) {
    output.automaticAdmissions.forEach((admission) => candidates.push(admission?.route));
  }
  return candidates
    .filter((route) => Array.isArray(route?.path) && route.path.length > 1)
    .map((route) => ({ label: route.algorithm || "C++ event", path: route.path }));
}

function sameFiniteValues(values) {
  return values.length > 0 && values.every((value) => Number.isFinite(value) && value === values[0]);
}

class DemoLandingApp {
  constructor(data) {
    this.data = data;
    this.simulator = new SimulatorView(byId("simulation-stage"), data);
    this.graph = new GraphView(byId("demo-graph-stage"), data.graph);
    this.scenarioId = "route";
    this.localIndex = 0;
    this.viewMode = "graph";
    this.routeMode = "event";
    this.playTimer = null;
    this.bindControls();
    this.renderStaticEvidence();
    this.selectScenario("route");
  }

  bindControls() {
    document.querySelectorAll("[data-scenario]").forEach((button) => {
      button.addEventListener("click", () => this.selectScenario(button.dataset.scenario));
    });
    byId("event-reset").addEventListener("click", () => {
      this.pause();
      this.localIndex = 0;
      this.selectCurrentEvent();
    });
    byId("event-previous").addEventListener("click", () => {
      this.pause();
      this.localIndex -= 1;
      this.selectCurrentEvent();
    });
    byId("event-next").addEventListener("click", () => {
      this.pause();
      this.localIndex += 1;
      this.selectCurrentEvent();
    });
    byId("event-play").addEventListener("click", () => this.play());
    byId("event-pause").addEventListener("click", () => this.pause());
    byId("show-demo-graph").addEventListener("click", () => this.setView("graph"));
    byId("show-demo-simulator").addEventListener("click", () => this.setView("simulator"));
    byId("show-demo-event-route").addEventListener("click", () => this.setRouteMode("event"));
    byId("show-demo-bfs").addEventListener("click", () => this.setRouteMode("bfs"));
    byId("show-demo-dijkstra").addEventListener("click", () => this.setRouteMode("dijkstra"));

    const dialog = byId("evidence-dialog");
    document.querySelectorAll("[data-open-evidence]").forEach((button) => {
      button.addEventListener("click", () => dialog.showModal());
    });
    byId("evidence-close").addEventListener("click", () => dialog.close());
    dialog.addEventListener("click", (event) => {
      if (event.target === dialog) dialog.close();
    });

    document.addEventListener("keydown", (event) => {
      if (dialog.open || event.target.closest("dialog, input")) return;
      if (event.key === "ArrowLeft") {
        event.preventDefault();
        this.pause();
        this.localIndex -= 1;
        this.selectCurrentEvent();
      } else if (event.key === "ArrowRight") {
        event.preventDefault();
        this.pause();
        this.localIndex += 1;
        this.selectCurrentEvent();
      } else if (event.key === " ") {
        if (event.target.closest("button, a")) return;
        event.preventDefault();
        if (this.playTimer) this.pause();
        else this.play();
      }
    });
  }

  renderStaticEvidence() {
    const tests = this.data.verification?.unitTests;
    const hasTestCounts = Number.isFinite(tests?.passed) && Number.isFinite(tests?.failed);
    const testTotal = hasTestCounts ? tests.passed + tests.failed : null;
    setText("proof-tests", hasTestCounts ? `${tests.passed}/${testTotal}` : "NOT_PROVIDED");
    setText("proof-events", this.data.events.length);
    const invariantStatus = this.data.verification?.finalInvariant?.status ?? "-";
    const sanitizerStatus = this.data.verification?.sanitizer?.status ?? "NOT_PROVIDED";
    const buildStatus = this.data.verification?.build?.status ?? "NOT_PROVIDED";
    const unitStatus = hasTestCounts
      ? `${tests.passed} PASS · ${tests.failed} FAIL`
      : (tests?.status ?? "NOT_PROVIDED");
    setText("proof-invariant", invariantStatus);
    setText("proof-build-status", buildStatus);
    setText("proof-unit-status", unitStatus);
    setText("proof-sanitizer-status", sanitizerStatus);
    setText("proof-state-status", `Invariant ${invariantStatus}`);
    setText("evidence-build-status", buildStatus);
    setText("evidence-test-status", unitStatus);
    setText("evidence-sanitizer-status", sanitizerStatus);
    setText("evidence-invariant-status", invariantStatus);
    setText("evidence-sanitizer-reason", this.data.verification?.sanitizer?.reason ?? "No description in the C++ evidence.");
    setText("schema-version", this.data.schemaVersion);
    setText("generator-language", `${this.data.generator.language} · ${this.data.generator.mode}`);
    const generatedAt = Number.isFinite(this.data.generatedAt?.epochSeconds)
      ? dateTimeFormat.format(new Date(this.data.generatedAt.epochSeconds * 1000))
      : (this.data.generatedAt?.utc ?? this.data.generatedAt?.local ?? "-");
    setText("source-generated", generatedAt);

    const finalState = this.data.events[this.data.events.length - 1]?.afterState;
    const finalStats = finalState?.statistics;
    const nodeCount = Array.isArray(this.data.graph?.nodes) ? this.data.graph.nodes.length : null;
    const totalSlots = Number.isFinite(finalStats?.totalSlots) ? finalStats.totalSlots : null;
    const occupied = Number.isFinite(finalStats?.occupiedSlots) ? finalStats.occupiedSlots : null;
    const active = Number.isFinite(finalStats?.activeSessions) ? finalStats.activeSessions : null;
    const holding = Number.isFinite(finalStats?.holdingVehicles) ? finalStats.holdingVehicles : null;
    const waiting = Number.isFinite(finalStats?.waitingVehicles) ? finalStats.waitingVehicles : null;
    const checkoutEvents = this.data.events.filter((event) => event.eventType === "CHECK_OUT");
    const fees = checkoutEvents.map((event) => event.output?.feeVnd).filter(Number.isFinite);
    const feeText = sameFiniteValues(fees) ? numberFormat.format(fees[0]) : "NOT_PROVIDED";
    const occupancyText = occupied !== null && totalSlots !== null ? `${occupied}/${totalSlots}` : "NOT_PROVIDED";
    const metric = (value) => value === null ? "NOT_PROVIDED" : numberFormat.format(value);

    setText("abstract-node-count", metric(nodeCount));
    setText("abstract-slot-count", metric(totalSlots));
    setText("abstract-fee", feeText);
    setText("abstract-occupied", occupancyText);
    setText("abstract-active", metric(active));
    setText("abstract-holding", metric(holding));
    setText("abstract-waiting", metric(waiting));
    setText("abstract-invariant", invariantStatus);
    setText("final-occupied", occupancyText);
    setText("final-active", metric(active));
    setText("final-holding", metric(holding));
    setText("final-waiting", metric(waiting));
    setText("final-invariant", invariantStatus);
    const finalInvariant = byId("final-invariant");
    if (finalInvariant) {
      finalInvariant.dataset.state = invariantStatus === "PASS" ? "pass" : "other";
    }

    const overflowCount = this.data.events.filter((event) => event.output?.decision === "OVERFLOW").length;
    const queuedCount = this.data.events.filter((event) => event.output?.decision === "QUEUED").length;
    const stackCount = this.data.events.filter((event) => event.eventType === "STACK_PUSH" || event.eventType === "STACK_POP").length;
    const fuzzyMatches = this.data.algorithms?.fuzzySearch?.matches ?? [];
    const fuzzyDistances = fuzzyMatches.map((match) => match.editDistance).filter(Number.isFinite);
    setText("case-fact-route", `${metric(nodeCount)} nodes · ${metric(totalSlots)} parking slots`);
    setText("case-fact-lecturer", `${SCENARIOS["lecturer-checkin"].events.length} events · slot & route`);
    setText("case-fact-student", `${SCENARIOS["student-checkin"].events.length} events · PARKED`);
    setText("case-fact-overflow", `${overflowCount} OVERFLOW · ${queuedCount} QUEUED`);
    setText("case-fact-lookup", "Hash lookup · relocation plan");
    setText("case-fact-relocation", `${stackCount} Stack operations · commit`);
    setText("case-fact-checkout", `${fuzzyMatches.length} OCR results · ${checkoutEvents.length} check-outs`);
    setText("case-fact-verification", `${this.data.algorithms?.mergeSort?.timeComplexity ?? "NOT_PROVIDED"} · invariant ${invariantStatus}`);

    const source = byId("source-indicator");
    source.dataset.state = "ready";
    source.lastChild.textContent = "C++17 data loaded";
  }

  selectScenario(id) {
    if (!SCENARIOS[id]) return;
    this.pause();
    this.scenarioId = id;
    this.localIndex = 0;
    document.querySelectorAll("[data-scenario]").forEach((button) => {
      if (button.dataset.scenario === id) button.setAttribute("aria-current", "true");
      else button.removeAttribute("aria-current");
    });
    setText("scenario-name", SCENARIOS[id].name);
    setText("scenario-summary", SCENARIOS[id].summary);
    this.setView(SCENARIOS[id].defaultView);
    this.renderProgress();
    this.selectCurrentEvent();
  }

  renderProgress() {
    const container = byId("scenario-progress");
    container.replaceChildren();
    SCENARIOS[this.scenarioId].events.forEach((eventIndex, index) => {
      const button = document.createElement("button");
      button.type = "button";
      button.dataset.localIndex = String(index);
      button.setAttribute("aria-label", `Step ${index + 1}: ${this.data.events[eventIndex].title}`);
      button.addEventListener("click", () => {
        this.pause();
        this.localIndex = index;
        this.selectCurrentEvent();
      });
      container.append(button);
    });
    this.renderEventLedger();
  }

  renderEventLedger() {
    const ledger = byId("scenario-event-ledger");
    ledger.replaceChildren();
    SCENARIOS[this.scenarioId].events.forEach((eventIndex, index) => {
      const event = this.data.events[eventIndex];
      const item = document.createElement("li");
      const button = document.createElement("button");
      const sequence = document.createElement("span");
      const title = document.createElement("strong");
      const type = document.createElement("small");
      button.type = "button";
      button.dataset.localIndex = String(index);
      sequence.textContent = `EVT ${String(event.sequence).padStart(2, "0")}`;
      title.textContent = event.title;
      type.textContent = `${event.eventType} · logicalStep ${event.logicalStep}`;
      button.append(sequence, title, type);
      button.addEventListener("click", () => {
        this.pause();
        this.localIndex = index;
        this.selectCurrentEvent();
      });
      item.append(button);
      ledger.append(item);
    });
  }

  selectCurrentEvent() {
    const scenario = SCENARIOS[this.scenarioId];
    this.localIndex = Math.max(0, Math.min(this.localIndex, scenario.events.length - 1));
    const globalIndex = scenario.events[this.localIndex];
    const event = this.data.events[globalIndex];

    setText("event-position", this.localIndex + 1);
    setText("event-total", scenario.events.length);
    setText("current-event-type", `${event.eventType} · C++ #${event.sequence}`);
    setText("scenario-title", event.title);
    setText("current-event-time", timeText(event.timestamp));
    setText("current-event-description", event.description);
    setText("evidence-title", event.title);
    renderDefinitionList(byId("event-input"), flatten(event.input));
    renderDefinitionList(byId("event-output"), flatten(event.output));

    const entities = byId("affected-entities");
    entities.replaceChildren();
    const affected = (event.affectedEntities ?? []).filter(Boolean);
    (affected.length ? affected : ["No entities declared."]).forEach((value) => {
      const item = document.createElement("li");
      item.textContent = value;
      entities.append(item);
    });

    this.simulator.update(event, globalIndex);
    this.updateGraph(event);
    document.querySelectorAll("#scenario-progress button").forEach((button, index) => {
      if (index === this.localIndex) button.setAttribute("aria-current", "step");
      else button.removeAttribute("aria-current");
    });
    document.querySelectorAll("#scenario-event-ledger button").forEach((button, index) => {
      if (index === this.localIndex) button.setAttribute("aria-current", "step");
      else button.removeAttribute("aria-current");
    });
    byId("event-previous").disabled = this.localIndex === 0;
    byId("event-next").disabled = this.localIndex === scenario.events.length - 1;
  }

  setView(mode) {
    if (mode !== "graph" && mode !== "simulator") return;
    this.viewMode = mode;
    document.querySelectorAll("[data-demo-view]").forEach((pane) => {
      pane.hidden = pane.dataset.demoView !== mode;
    });
    document.querySelectorAll("[data-demo-legend]").forEach((legend) => {
      legend.hidden = legend.dataset.demoLegend !== mode;
    });
    byId("show-demo-graph").setAttribute("aria-pressed", String(mode === "graph"));
    byId("show-demo-simulator").setAttribute("aria-pressed", String(mode === "simulator"));
    setText("visual-title", mode === "graph" ? "Weighted graph" : "Snapshot-based operations layout");
  }

  setRouteMode(mode) {
    if (!['event', 'bfs', 'dijkstra'].includes(mode)) return;
    this.routeMode = mode;
    byId("show-demo-event-route").setAttribute("aria-pressed", String(mode === "event"));
    byId("show-demo-bfs").setAttribute("aria-pressed", String(mode === "bfs"));
    byId("show-demo-dijkstra").setAttribute("aria-pressed", String(mode === "dijkstra"));
    const scenario = SCENARIOS[this.scenarioId];
    const event = this.data.events[scenario.events[this.localIndex]];
    this.updateGraph(event);
  }

  updateGraph(event) {
    let routes = [];
    let caption = `C++ event #${event.sequence} provides no route; the graph keeps its topology and snapshot.`;
    if (this.routeMode === "bfs") {
      const bfs = this.data.algorithms?.routeComparison?.bfs;
      if (Array.isArray(bfs?.path)) routes = [{ label: "BFS", path: bfs.path }];
      caption = bfs ? `BFS: ${bfs.path.join(" → ")} · ${bfs.edgeCount} edges · ${numberFormat.format(bfs.totalWeightMeters)} m.` : "No BFS result in demo.json.";
    } else if (this.routeMode === "dijkstra") {
      const dijkstra = this.data.algorithms?.routeComparison?.dijkstra;
      if (Array.isArray(dijkstra?.path)) routes = [{ label: "Dijkstra", path: dijkstra.path }];
      caption = dijkstra ? `Dijkstra: ${dijkstra.path.join(" → ")} · ${dijkstra.edgeCount} edges · ${numberFormat.format(dijkstra.totalWeightMeters)} m.` : "No Dijkstra result in demo.json.";
    } else {
      routes = eventRoutes(event);
      if (routes.length) caption = `${routes.length} routes read directly from C++ event #${event.sequence} output.`;
    }
    setText("demo-graph-caption", caption);
    this.graph.update(routes, event.afterState);
  }

  play() {
    if (this.playTimer) return;
    const scenario = SCENARIOS[this.scenarioId];
    if (scenario.events.length === 1) {
      this.selectCurrentEvent();
      return;
    }
    if (this.localIndex === scenario.events.length - 1) {
      this.localIndex = 0;
      this.selectCurrentEvent();
    }
    byId("event-play").disabled = true;
    byId("event-pause").disabled = false;
    document.documentElement.classList.add("is-replaying");
    document.querySelector("#simulation-stage svg")?.unpauseAnimations?.();
    const tick = () => {
      if (this.localIndex >= scenario.events.length - 1) {
        this.pause();
        return;
      }
      this.localIndex += 1;
      this.selectCurrentEvent();
      this.playTimer = window.setTimeout(tick, 2100);
    };
    this.playTimer = window.setTimeout(tick, 1800);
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
  try {
    const response = await fetch("./data/demo.json", { cache: "no-store", headers: { Accept: "application/json" } });
    if (!response.ok) throw new Error(`HTTP ${response.status} while reading demo.json.`);
    const data = requireEvidence(await response.json());
    new DemoLandingApp(data);
    byId("event-pause").disabled = true;
  } catch (error) {
    document.querySelector("main").hidden = true;
    byId("load-error").hidden = false;
    byId("load-error-message").textContent = error instanceof Error ? error.message : String(error);
    const source = byId("source-indicator");
    source.dataset.state = "error";
    source.lastChild.textContent = "Unable to load demo.json";
  }
}

start();
