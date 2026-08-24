const SVG_NS = "http://www.w3.org/2000/svg";

const POSITIONS = {
  GATE_A: [142, 218],
  GATE_B: [142, 594],
  J0: [315, 365],
  JS: [495, 174],
  JL: [495, 360],
  JC: [495, 568],
  SM01: [675, 168],
  SM02: [805, 168],
  SM03: [935, 168],
  LM01: [675, 352],
  LM02: [805, 352],
  LM03: [935, 352],
  LM04: [1065, 352],
  SC01: [710, 530],
  SC02: [855, 530],
  LC01: [710, 638],
  LC02: [855, 638],
  HOLDING: [1060, 560],
  QUEUE: [55, 305],
  TEMP_0: [555, 305],
  TEMP_1: [555, 390],
};

const SITE_ZONES = [
  { id: "student-motorcycles", label: "STUDENT MOTORCYCLES", kind: "student", x: 615, y: 88, width: 390, height: 148 },
  { id: "lecturer-motorcycles", label: "LECTURER MOTORCYCLES", kind: "lecturer", x: 615, y: 272, width: 515, height: 150 },
  { id: "cars", label: "CAR PARK", kind: "car", x: 625, y: 448, width: 310, height: 262 },
];

const ZONE_HEADER_HEIGHT = 28;

function svg(name, attributes = {}, text = "") {
  const node = document.createElementNS(SVG_NS, name);
  Object.entries(attributes).forEach(([key, value]) => node.setAttribute(key, String(value)));
  if (text) node.textContent = text;
  return node;
}

function setText(id, value) {
  const node = document.getElementById(id);
  if (node) node.textContent = value ?? "-";
}

function point(nodeId) {
  return POSITIONS[nodeId] ?? null;
}

function pathFromPoints(points) {
  const valid = points.filter(Boolean);
  if (valid.length === 0) return "";
  return valid.map(([x, y], index) => `${index === 0 ? "M" : "L"} ${x} ${y}`).join(" ");
}

function pathFromNodes(nodeIds) {
  return pathFromPoints((nodeIds ?? []).map(point));
}

function formatClock(timestamp) {
  return timestamp?.local?.slice(11, 19) ?? "--:--:--";
}

function formatNumber(value) {
  return Number.isFinite(value) ? new Intl.NumberFormat("en-US").format(value) : "-";
}

function algorithmFor(event) {
  switch (event.eventType) {
    case "ROUTE_COMPARISON": return "BFS ↔ Dijkstra";
    case "CHECK_IN": return event.output?.decision === "QUEUED" ? "Linked Queue · FIFO" : "Dijkstra · Hash Table";
    case "HASH_LOOKUP": return "Hash Table · O(1) average";
    case "RELOCATION_PLAN": return "Min-Heap + Linked Stack";
    case "STACK_PUSH":
    case "STACK_POP": return "Linked Stack · LIFO";
    case "RELOCATION_COMMIT": return "Stack + Holding Queue + Dijkstra";
    case "FUZZY_SEARCH": return "Levenshtein · Top-3";
    case "CHECK_OUT": return "Hash Table + Queue + Dijkstra";
    case "MERGE_SORT": return "Merge Sort · O(n log n)";
    case "INVARIANT_CHECK": return "validateInvariants()";
    default: return event.output?.algorithm ?? "C++17 core";
  }
}

function decisionFor(event) {
  if (event.eventType === "CHECK_IN") return event.output?.decision ?? "-";
  if (event.eventType === "CHECK_OUT") return `${event.output?.decision ?? "CHECKED_OUT"} · ${formatNumber(event.output?.feeVnd)} VND`;
  if (event.eventType === "RELOCATION_PLAN") return event.output?.decision ?? "RELOCATION_REQUIRED";
  if (event.eventType === "RELOCATION_COMMIT") return event.output?.success ? "RELOCATION COMMITTED" : "COMMIT FAILED";
  if (event.eventType === "HASH_LOOKUP") return event.output?.found ? "FOUND" : "NOT FOUND";
  if (event.eventType === "FUZZY_SEARCH") return `${event.output?.matches?.length ?? 0} MATCHES`;
  if (event.eventType === "INVARIANT_CHECK") return event.output?.passed ? "PASS" : "FAIL";
  if (event.eventType === "MERGE_SORT") return "SORTED";
  if (event.eventType.startsWith("STACK_")) return event.input?.operation ?? "STACK";
  return "ANALYSIS";
}

function actionFor(event) {
  const output = event.output ?? {};
  switch (event.eventType) {
    case "ROUTE_COMPARISON":
      return `Both reach ${output.dijkstra?.destinationSlotId}: BFS ${output.bfs?.totalWeightMeters} m; Dijkstra ${output.dijkstra?.totalWeightMeters} m.`;
    case "CHECK_IN":
      if (output.decision === "QUEUED") return `${event.input.cardId} has no compatible slot and enters the FIFO Queue at position ${output.queuePosition}.`;
      if (output.decision === "OVERFLOW") return `${event.input.cardId} travels ${output.route?.totalWeightMeters} m to ${output.slotId} and is marked as overflow.`;
      return `${event.input.cardId} passes the gate, travels ${output.route?.totalWeightMeters} m, and parks at ${output.slotId}.`;
    case "HASH_LOOKUP":
      return `Look up card ${event.input.cardId} and locate the vehicle at ${output.session?.slotId || "Holding"}.`;
    case "RELOCATION_PLAN":
      return `The Min-Heap selects ${output.relocation?.targetStudentCardId}; the Stack records relocation order ${output.relocation?.temporaryRemovalOrder?.map((item) => item.slotId).join(" → ")}.`;
    case "STACK_PUSH":
      return `Move ${event.input?.operand?.cardId} from ${event.input?.operand?.slotId} to the temporary area; the new item is at TOP.`;
    case "STACK_POP":
      return `Remove ${event.input?.operand?.cardId} from TOP and restore it to ${event.input?.operand?.slotId}.`;
    case "RELOCATION_COMMIT":
      return `${output.movedStudentCardId} moves to Holding; ${output.lecturerCardId} is routed to ${output.lecturerSlotId}.`;
    case "FUZZY_SEARCH":
      return `The camera reads "${event.input?.rawQuery}"; Levenshtein returns the ${output.matches?.length ?? 0} closest license plates.`;
    case "CHECK_OUT": {
      const admission = output.automaticAdmissions?.[0];
      const source = admission?.fromHolding ? "Holding" : "Queue";
      return `${event.input.cardId} leaves ${output.releasedSlotId} with a ${formatNumber(output.feeVnd)} VND fee; ${admission?.cardId ?? "the waiting vehicle"} enters automatically from ${source}.`;
    }
    case "MERGE_SORT":
      return `Sort ${event.input?.before?.length ?? 0} records by descending fee, with history ID as the tie-breaker.`;
    case "INVARIANT_CHECK":
      return output.passed ? "C++ validates all invariants: no duplicate slots and consistent Hash/Queue/Holding state." : "Invariant violation detected.";
    default:
      return event.description;
  }
}

function activePhases(eventType) {
  if (["CHECK_IN", "CHECK_OUT", "RELOCATION_COMMIT"].includes(eventType)) return ["capture", "lookup", "route", "commit"];
  if (eventType === "ROUTE_COMPARISON") return ["route"];
  if (eventType === "HASH_LOOKUP") return ["capture", "lookup"];
  if (eventType === "FUZZY_SEARCH") return ["capture", "lookup"];
  if (["RELOCATION_PLAN", "STACK_PUSH", "STACK_POP"].includes(eventType)) return ["lookup", "commit"];
  return ["lookup", "commit"];
}

function routesFor(event) {
  const routes = [];
  const add = (label, route, kind = "primary") => {
    if (route?.found && Array.isArray(route.path) && route.path.length > 1) routes.push({ label, route, kind });
  };
  if (event.eventType === "ROUTE_COMPARISON") {
    add("BFS", event.output?.bfs, "secondary");
    add("Dijkstra", event.output?.dijkstra, "primary");
  } else {
    add(event.output?.route?.algorithm ?? "Route", event.output?.route);
    add(event.output?.lecturerRoute?.algorithm ?? "Route", event.output?.lecturerRoute);
    (event.output?.automaticAdmissions ?? []).forEach((item) => add(item.route?.algorithm ?? "Admission", item.route));
  }
  return routes;
}

function cardFromRequest(request) {
  return {
    cardId: request.cardId,
    plate: request.plate,
    role: request.role,
    vehicleType: request.vehicleType,
    status: "QUEUED",
    overflow: false,
  };
}

function vehicleClass(session) {
  const classes = ["sim-vehicle"];
  classes.push(session.role === "LECTURER" ? "is-lecturer" : "is-student");
  if (session.overflow) classes.push("is-overflow");
  if (session.status === "HOLDING") classes.push("is-holding");
  if (session.status === "QUEUED") classes.push("is-queued");
  return classes.join(" ");
}

function createVehicle(session, position, options = {}) {
  const reduceMotion = window.matchMedia?.("(prefers-reduced-motion: reduce)").matches ?? false;
  const group = svg("g", {
    class: `${vehicleClass(session)}${options.focus ? " is-focus" : ""}${options.moving ? " is-moving" : ""}`,
    "data-card-id": session.cardId,
    "aria-label": `${session.cardId}, ${session.plate ?? "no license plate"}, ${session.status ?? "moving"}`,
  });
  if (!options.moving || reduceMotion) group.setAttribute("transform", `translate(${position[0]} ${position[1]})`);

  const shadow = svg("ellipse", { class: "vehicle-shadow", cx: 0, cy: 5, rx: session.vehicleType === "CAR" ? 25 : 13, ry: session.vehicleType === "CAR" ? 35 : 25 });
  group.append(shadow);
  if (session.vehicleType === "CAR") {
    group.append(
      svg("rect", { class: "vehicle-body", x: -22, y: -35, width: 44, height: 70, rx: 9 }),
      svg("path", { class: "vehicle-window", d: "M -15 -20 L 15 -20 L 18 -5 L -18 -5 Z" }),
      svg("path", { class: "vehicle-window", d: "M -18 7 L 18 7 L 15 23 L -15 23 Z" }),
      svg("rect", { class: "vehicle-light", x: -16, y: -37, width: 8, height: 4, rx: 2 }),
      svg("rect", { class: "vehicle-light", x: 8, y: -37, width: 8, height: 4, rx: 2 }),
    );
  } else {
    group.append(
      svg("ellipse", { class: "vehicle-wheel", cx: 0, cy: -21, rx: 7, ry: 11 }),
      svg("ellipse", { class: "vehicle-wheel", cx: 0, cy: 22, rx: 7, ry: 11 }),
      svg("path", { class: "vehicle-body", d: "M -7 -17 Q 0 -25 7 -17 L 9 13 Q 0 22 -9 13 Z" }),
      svg("circle", { class: "vehicle-seat", cx: 0, cy: 2, r: 7 }),
      svg("path", { class: "vehicle-handle", d: "M -11 -12 L 11 -12" }),
    );
  }

  if (options.moving && options.path && !reduceMotion) {
    group.append(svg("animateMotion", {
      dur: options.duration ?? "2.6s",
      path: options.path,
      rotate: "auto",
      fill: "freeze",
      begin: "0.15s",
    }));
  }

  if (!options.moving || options.label) {
    const label = svg("g", { class: "vehicle-label", transform: `translate(0 ${session.vehicleType === "CAR" ? 52 : 42})` });
    label.append(svg("rect", { x: -32, y: -11, width: 64, height: 19, rx: 3 }));
    label.append(svg("text", { x: 0, y: 3, "text-anchor": "middle" }, session.cardId));
    group.append(label);
  }
  return group;
}

function drawTree(layer, x, y, scale = 1) {
  const group = svg("g", { class: "campus-tree", transform: `translate(${x} ${y}) scale(${scale})` });
  group.append(svg("circle", { cx: 0, cy: 0, r: 20 }), svg("circle", { cx: -12, cy: 8, r: 13 }), svg("circle", { cx: 12, cy: 8, r: 13 }), svg("circle", { class: "tree-center", cx: 0, cy: 6, r: 5 }));
  layer.append(group);
}

function drawParkingZone(layer, zone) {
  const group = svg("g", { class: "parking-zone", "data-zone-id": zone.id });
  group.append(
    svg("rect", { class: `zone-ground is-${zone.kind}`, x: zone.x, y: zone.y, width: zone.width, height: zone.height, rx: 5 }),
    svg("rect", { class: `zone-header is-${zone.kind}`, x: zone.x, y: zone.y, width: zone.width, height: ZONE_HEADER_HEIGHT, rx: 5 }),
    svg("text", { class: "zone-title", x: zone.x + 15, y: zone.y + 19 }, zone.label),
  );
  layer.append(group);
}

function renderSite(svgRoot, event) {
  const defs = svg("defs");
  const asphalt = svg("pattern", { id: "asphalt", width: 24, height: 24, patternUnits: "userSpaceOnUse" });
  asphalt.append(svg("rect", { width: 24, height: 24, fill: "#303b43" }), svg("circle", { cx: 5, cy: 8, r: 0.8, fill: "#47545d" }), svg("circle", { cx: 18, cy: 17, r: 0.7, fill: "#202a31" }));
  const shadow = svg("filter", { id: "soft-shadow", x: "-40%", y: "-40%", width: "180%", height: "180%" });
  shadow.append(svg("feDropShadow", { dx: 0, dy: 4, stdDeviation: 5, "flood-color": "#102431", "flood-opacity": 0.22 }));
  defs.append(asphalt, shadow);
  svgRoot.append(defs);

  const base = svg("g", { class: "site-base" });
  base.append(svg("rect", { class: "sim-ground", x: 0, y: 0, width: 1200, height: 720 }));
  base.append(svg("rect", { class: "public-road", x: 0, y: 0, width: 110, height: 720 }));
  for (let y = 20; y < 720; y += 66) base.append(svg("line", { class: "public-road-mark", x1: 55, y1: y, x2: 55, y2: y + 34 }));
  base.append(svg("text", { class: "road-label", x: 27, y: 690, transform: "rotate(-90 27 690)" }, "CAMPUS INTERNAL ROAD"));

  base.append(
    svg("rect", { class: "campus-building", x: 615, y: 18, width: 390, height: 58, rx: 4 }),
    svg("text", { class: "building-label", x: 810, y: 46, "text-anchor": "middle" }, "LECTURE HALLS"),
    svg("text", { class: "building-sub", x: 810, y: 64, "text-anchor": "middle" }, "VNUHCM - UNIVERSITY OF SCIENCE"),
    svg("rect", { class: "security-building", x: 118, y: 130, width: 82, height: 52, rx: 4 }),
    svg("text", { class: "booth-label", x: 159, y: 154, "text-anchor": "middle" }, "SECURITY"),
    svg("text", { class: "booth-sub", x: 159, y: 169, "text-anchor": "middle" }, "RFID · OCR"),
  );

  const roadRoutes = [
    [POSITIONS.GATE_A, POSITIONS.J0, POSITIONS.JS, [610, 160]],
    [POSITIONS.J0, POSITIONS.JL, [610, 355]],
    [POSITIONS.GATE_B, POSITIONS.J0],
    [POSITIONS.J0, POSITIONS.JC, [610, 568]],
  ];
  roadRoutes.forEach((road) => {
    const d = pathFromPoints(road);
    base.append(svg("path", { class: "campus-road", d }), svg("path", { class: "campus-lane-mark", d }));
  });

  SITE_ZONES.forEach((zone) => drawParkingZone(base, zone));

  drawTree(base, 250, 110, 0.9);
  drawTree(base, 360, 90, 0.75);
  drawTree(base, 1080, 88, 0.85);
  drawTree(base, 1135, 660, 0.8);
  drawTree(base, 265, 650, 0.75);

  base.append(
    svg("rect", { class: "holding-bay", x: 985, y: 448, width: 150, height: 262, rx: 5 }),
    svg("rect", { class: "holding-header", x: 985, y: 448, width: 150, height: ZONE_HEADER_HEIGHT, rx: 5 }),
    svg("text", { class: "holding-title", x: 1060, y: 467, "text-anchor": "middle" }, "HOLDING"),
    svg("text", { class: "holding-sub", x: 1060, y: 488, "text-anchor": "middle" }, "FIFO Queue after relocation"),
    svg("rect", { class: "temp-apron", x: 510, y: 235, width: 90, height: 210, rx: 3 }),
    svg("rect", { class: "temp-header", x: 510, y: 235, width: 90, height: ZONE_HEADER_HEIGHT, rx: 3 }),
    svg("text", { class: "temp-label", x: 555, y: 254, "text-anchor": "middle" }, "TEMPORARY STACK"),
    svg("rect", { class: "queue-lane-map", x: 14, y: 235, width: 82, height: 235, rx: 4 }),
    svg("rect", { class: "queue-header", x: 14, y: 235, width: 82, height: ZONE_HEADER_HEIGHT, rx: 4 }),
    svg("text", { class: "queue-map-title", x: 55, y: 254, "text-anchor": "middle" }, "QUEUE FIFO"),
  );

  ["GATE_A", "GATE_B"].forEach((gateId) => {
    const [x, y] = POSITIONS[gateId];
    const open = ["CHECK_IN", "CHECK_OUT", "RELOCATION_COMMIT"].includes(event.eventType);
    const gate = svg("g", { class: `campus-gate${open ? " is-open" : ""}`, transform: `translate(${x} ${y})` });
    gate.append(
      svg("rect", { class: "gate-post", x: -18, y: -24, width: 12, height: 48, rx: 2 }),
      svg("rect", { class: "gate-barrier", x: -7, y: -4, width: 72, height: 8, rx: 3 }),
      svg("circle", { class: "gate-signal", cx: -12, cy: -31, r: 6 }),
      svg("text", { class: "gate-label", x: 0, y: 48, "text-anchor": "middle" }, gateId.replace("_", " ")),
    );
    const camera = svg("g", { class: `gate-camera${event.eventType === "FUZZY_SEARCH" && gateId === "GATE_A" ? " is-scanning" : ""}`, transform: "translate(27 -34)" });
    camera.append(svg("rect", { x: -11, y: -8, width: 22, height: 16, rx: 3 }), svg("circle", { cx: 4, cy: 0, r: 4 }), svg("path", { class: "camera-mast", d: "M -5 8 L -5 25" }));
    gate.append(camera);
    base.append(gate);
  });

  svgRoot.append(base);
}

function renderSlots(svgRoot, slots, activeCardIds) {
  const layer = svg("g", { class: "slot-layer" });
  (slots ?? []).forEach((slot) => {
    const position = point(slot.slotId);
    if (!position) return;
    const isCar = slot.vehicleType === "CAR";
    const width = isCar ? 96 : 72;
    const height = isCar ? 86 : 82;
    const group = svg("g", {
      class: `parking-slot${slot.zone === "LECTURER" ? " is-lecturer" : " is-student"}${slot.occupied ? " is-occupied" : ""}${activeCardIds.has(slot.occupiedCardId) ? " is-target" : ""}`,
      transform: `translate(${position[0]} ${position[1]})`,
      "data-slot-id": slot.slotId,
    });
    group.append(
      svg("rect", { x: -width / 2, y: -height / 2, width, height, rx: 2 }),
      svg("text", { class: "slot-id", x: 0, y: -height / 2 + 16, "text-anchor": "middle" }, slot.slotId),
    );
    if (!slot.occupied) {
      group.append(svg("text", { class: "slot-state", x: 0, y: height / 2 - 8, "text-anchor": "middle" }, "FREE"));
    }
    layer.append(group);
  });
  svgRoot.append(layer);
}

function renderRoutes(svgRoot, event) {
  const layer = svg("g", { class: "sim-route-layer" });
  const reduceMotion = window.matchMedia?.("(prefers-reduced-motion: reduce)").matches ?? false;
  routesFor(event).forEach(({ label, route, kind }) => {
    const routePath = pathFromNodes(route.path);
    if (!routePath) return;
    const path = svg("path", { class: `sim-route is-${kind}`, d: routePath });
    path.append(svg("title", {}, `${label}: ${route.path.join(" → ")} · ${route.totalWeightMeters} m`));
    layer.append(path);
    const destination = point(route.path[route.path.length - 1]);
    if (destination) {
      const plotter = svg("circle", {
        class: `route-plotter is-${kind}`,
        cx: reduceMotion ? destination[0] : 0,
        cy: reduceMotion ? destination[1] : 0,
        r: kind === "primary" ? 5 : 4,
      });
      if (!reduceMotion) {
        plotter.append(svg("animateMotion", { dur: "1.05s", path: routePath, fill: "freeze", begin: "0s" }));
      }
      layer.append(plotter);
    }
  });
  svgRoot.append(layer);
}

function focusCards(event) {
  const ids = new Set();
  const add = (value) => { if (typeof value === "string" && (value.startsWith("SV") || value.startsWith("GV"))) ids.add(value); };
  add(event.input?.cardId);
  add(event.output?.movedStudentCardId);
  add(event.output?.lecturerCardId);
  add(event.output?.session?.cardId);
  add(event.output?.relocation?.targetStudentCardId);
  add(event.input?.operand?.cardId);
  (event.output?.automaticAdmissions ?? []).forEach((item) => add(item.cardId));
  return ids;
}

function stackPositions(event) {
  const positions = new Map();
  if (!["STACK_PUSH", "STACK_POP"].includes(event.eventType)) return positions;
  (event.output?.afterTopToBottom ?? []).slice().reverse().forEach((item, index) => {
    positions.set(item.cardId, POSITIONS[`TEMP_${Math.min(index, 1)}`]);
  });
  return positions;
}

function renderVehicles(svgRoot, event) {
  const layer = svg("g", { class: "vehicle-layer" });
  const state = event.afterState ?? {};
  const focus = focusCards(event);
  const tempPositions = stackPositions(event);
  const animatedCards = new Set();

  if (event.eventType === "CHECK_IN" && event.output?.route?.found) animatedCards.add(event.input.cardId);
  if (event.eventType === "RELOCATION_COMMIT") {
    animatedCards.add(event.output?.lecturerCardId);
    animatedCards.add(event.output?.movedStudentCardId);
  }
  if (event.eventType === "CHECK_OUT") {
    (event.output?.automaticAdmissions ?? []).forEach((item) => animatedCards.add(item.cardId));
  }

  (state.activeSessions ?? []).forEach((session) => {
    if (animatedCards.has(session.cardId)) return;
    const position = tempPositions.get(session.cardId)
      ?? (session.status === "HOLDING" ? POSITIONS.HOLDING : point(session.slotId));
    if (!position) return;
    layer.append(createVehicle(session, position, { focus: focus.has(session.cardId) }));
  });

  const waiting = (state.waitingQueues ?? []).flatMap((queue) => queue.frontToRear ?? []);
  waiting.forEach((request, index) => {
    const position = [POSITIONS.QUEUE[0], POSITIONS.QUEUE[1] + index * 55];
    layer.append(createVehicle(cardFromRequest(request), position, { focus: focus.has(request.cardId) }));
  });

  if (event.eventType === "CHECK_IN" && event.output?.route?.found) {
    const finalSession = (state.activeSessions ?? []).find((session) => session.cardId === event.input.cardId);
    if (finalSession) {
      layer.append(createVehicle(finalSession, POSITIONS.GATE_A, {
        moving: true,
        focus: true,
        path: pathFromNodes(event.output.route.path),
      }));
    }
  }

  if (event.eventType === "RELOCATION_PLAN") {
    const lecturer = event.output?.relocation?.lecturerRequest;
    if (lecturer) layer.append(createVehicle(lecturer, [230, 218], { focus: true }));
  }

  if (event.eventType === "RELOCATION_COMMIT") {
    const lecturer = (state.activeSessions ?? []).find((session) => session.cardId === event.output?.lecturerCardId);
    if (lecturer) {
      layer.append(createVehicle(lecturer, POSITIONS.GATE_A, {
        moving: true,
        focus: true,
        path: pathFromNodes(event.output?.lecturerRoute?.path),
        duration: "3s",
      }));
    }
  }

  if (event.eventType === "CHECK_OUT") {
    (event.output?.automaticAdmissions ?? []).forEach((admission) => {
      const admitted = (state.activeSessions ?? []).find((session) => session.cardId === admission.cardId);
      if (!admitted || admission.fromHolding || !admission.route?.found) return;
      layer.append(createVehicle(admitted, point(admission.route.path[0]), {
        moving: true,
        focus: true,
        path: pathFromNodes(admission.route.path),
        duration: "3.1s",
      }));
    });
  }

  svgRoot.append(layer);
}

function eventRailContent(event) {
  const panel = (title, facts, type = "info") => ({ title, facts, type });
  if (event.eventType === "ROUTE_COMPARISON") {
    return panel("TWO OPTIMIZATION OBJECTIVES", [
      `BFS: ${event.output.bfs.edgeCount} edges · ${event.output.bfs.totalWeightMeters} m`,
      `Dijkstra: ${event.output.dijkstra.edgeCount} edges · ${event.output.dijkstra.totalWeightMeters} m`,
    ]);
  } else if (event.eventType === "HASH_LOOKUP") {
    return panel("HASH TABLE LOOKUP", [`Key: ${event.input.cardId}`, `Result: ${event.output.session?.plate} · ${event.output.session?.slotId}`], "success");
  } else if (event.eventType === "RELOCATION_PLAN") {
    return panel(`RELOCATION PLAN ${event.output.relocation?.planId ?? "no ID"}`, [
      `Min-Heap selects earliest overflow vehicle: ${event.output.relocation?.targetStudentCardId}`,
      `Stack blockers: ${event.output.relocation?.temporaryRemovalOrder?.map((item) => item.slotId).join(" → ")}`,
    ], "warning");
  } else if (["STACK_PUSH", "STACK_POP"].includes(event.eventType)) {
    const before = event.output?.beforeTopToBottom?.map((item) => item.slotId).join(" · ") || "∅";
    const after = event.output?.afterTopToBottom?.map((item) => item.slotId).join(" · ") || "∅";
    return panel(`${event.input.operation} · LINKED STACK (TOP → BOTTOM)`, [`Before: ${before}`, `After: ${after}`], "warning");
  } else if (event.eventType === "FUZZY_SEARCH") {
    const matches = (event.output.matches ?? []).map((match) => `#${match.rank} ${match.plate} · d=${match.editDistance}`).join("     ");
    return panel(`CAM-SV-01 · OCR "${event.input.rawQuery}"`, [`Normalized: ${event.output.normalizedQuery}`, matches], "camera");
  } else if (event.eventType === "CHECK_OUT") {
    return panel(`CHECK-OUT RECEIPT · ${event.input.cardId}`, [
      `${event.output.parkedMinutes} minutes · ${formatNumber(event.output.feeVnd)} VND`,
      `Released ${event.output.releasedSlotId} · automatically admitted ${event.output.automaticAdmissions?.[0]?.cardId ?? "none"}`,
    ], "success");
  } else if (event.eventType === "MERGE_SORT") {
    const top = (event.output.after ?? []).slice(0, 3).map((entry, index) => `${index + 1}. ${entry.cardId} · ${formatNumber(entry.feeVnd)} VND`).join("     ");
    return panel("MERGE SORT · FEE DESCENDING", [`${event.input.before?.length ?? 0} records · ${event.output.timeComplexity}`, top], "info");
  } else if (event.eventType === "INVARIANT_CHECK") {
    return panel(event.output.passed ? "SYSTEM INVARIANTS · PASS" : "SYSTEM INVARIANTS · FAIL", [
      event.output.passed ? "No duplicate slots · Consistent Hash state · Valid Queue/Holding state" : (event.output.violations ?? []).join(" · "),
      `Checked by ${event.output.checkedBy}`,
    ], event.output.passed ? "success" : "warning");
  }
  return panel(event.title, [event.description, `${event.eventType} · logical step ${event.logicalStep ?? event.sequence}`]);
}

function renderEventRail(event) {
  const rail = document.getElementById("sim-event-rail");
  if (!rail) return;
  const content = eventRailContent(event);
  const title = document.createElement("strong");
  title.className = "rail-title";
  title.textContent = content.title;
  const facts = content.facts.slice(0, 2).map((fact) => {
    const node = document.createElement("span");
    node.className = "rail-fact";
    node.textContent = fact ?? "No data available";
    return node;
  });
  rail.className = `map-event-rail is-${content.type}`;
  rail.replaceChildren(title, ...facts);
}

export class SimulatorView {
  constructor(container, data) {
    this.container = container;
    this.data = data;
  }

  update(event, index) {
    const focus = focusCards(event);
    const root = svg("svg", {
      viewBox: "0 0 1200 720",
      role: "img",
      "aria-labelledby": "sim-title sim-description",
      preserveAspectRatio: "xMidYMid meet",
    });
    root.append(svg("title", { id: "sim-title" }, `Step ${event.sequence}: ${event.title}`));
    root.append(svg("desc", { id: "sim-description" }, `${event.description} State comes from the C++ demo.json export.`));
    renderSite(root, event);
    renderSlots(root, event.afterState?.slots, focus);
    renderRoutes(root, event);
    renderVehicles(root, event);
    this.container.replaceChildren(root);
    renderEventRail(event);

    setText("sim-sequence", `${String(event.sequence).padStart(2, "0")} / ${this.data.events.length}`);
    setText("sim-clock", `${formatClock(event.timestamp)} · Asia/Ho_Chi_Minh`);
    setText("sim-algorithm", algorithmFor(event));
    setText("sim-decision", decisionFor(event));
    setText("sim-action", actionFor(event));
    const before = event.beforeState?.statistics ?? {};
    const after = event.afterState?.statistics ?? {};
    setText("sim-occupancy-diff", `${formatNumber(before.occupiedSlots)} → ${formatNumber(after.occupiedSlots)}`);
    setText("sim-queue-diff", `${formatNumber(before.waitingVehicles)} → ${formatNumber(after.waitingVehicles)}`);
    setText("sim-holding-diff", `${formatNumber(before.holdingVehicles)} → ${formatNumber(after.holdingVehicles)}`);

    const phases = new Set(activePhases(event.eventType));
    document.querySelectorAll("[data-console-phase]").forEach((item) => {
      item.classList.toggle("is-active", phases.has(item.dataset.consolePhase));
    });
    this.container.dataset.eventType = event.eventType;
    this.container.dataset.eventIndex = String(index);
  }
}
