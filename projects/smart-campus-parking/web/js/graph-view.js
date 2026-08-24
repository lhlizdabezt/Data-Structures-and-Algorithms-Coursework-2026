const SVG_NS = "http://www.w3.org/2000/svg";

function svgElement(name, attributes = {}) {
  const element = document.createElementNS(SVG_NS, name);
  for (const [key, value] of Object.entries(attributes)) {
    element.setAttribute(key, String(value));
  }
  return element;
}

function appendText(parent, name, value, attributes = {}) {
  const element = svgElement(name, attributes);
  element.textContent = value;
  parent.append(element);
  return element;
}

function routeContainsEdge(path, edge) {
  if (!Array.isArray(path)) return false;
  for (let index = 1; index < path.length; index += 1) {
    const from = path[index - 1];
    const to = path[index];
    if (edge.from === from && edge.to === to) return true;
    if (edge.bidirectional && edge.from === to && edge.to === from) return true;
  }
  return false;
}

function nodeShape(node) {
  const { x, y } = node.view;
  if (node.type === "GATE") {
    return svgElement("polygon", {
      class: "node-shape",
      points: `${x},${y - 25} ${x + 25},${y} ${x},${y + 25} ${x - 25},${y}`,
    });
  }
  if (node.type === "JUNCTION") {
    return svgElement("circle", { class: "node-shape", cx: x, cy: y, r: 19 });
  }
  return svgElement("rect", {
    class: "node-shape",
    x: x - 31,
    y: y - 20,
    width: 62,
    height: 40,
    rx: 1,
  });
}

export class GraphView {
  constructor(container, graph) {
    this.container = container;
    this.graph = graph;
    this.nodeById = new Map(graph.nodes.map((node) => [node.id, node]));
    this.routes = [];
    this.state = null;
    this.render();
  }

  update(routes, state) {
    this.routes = Array.isArray(routes) ? routes.filter((route) => Array.isArray(route.path)) : [];
    this.state = state ?? null;
    this.render();
  }

  render() {
    this.container.replaceChildren();
    const svg = svgElement("svg", {
      viewBox: "0 0 970 720",
      role: "img",
      "aria-labelledby": "parking-map-title parking-map-description",
      preserveAspectRatio: "xMidYMid meet",
    });
    appendText(svg, "title", "Weighted parking graph", { id: "parking-map-title" });
    appendText(
      svg,
      "desc",
      "Nodes and edges come from demo.json. Highlighted segments belong to routes returned by C++.",
      { id: "parking-map-description" },
    );

    const edgeLayer = svgElement("g", { class: "edge-layer" });
    for (const edge of this.graph.edges) {
      const from = this.nodeById.get(edge.from);
      const to = this.nodeById.get(edge.to);
      if (!from || !to) continue;

      let routeClass = "";
      this.routes.forEach((route, index) => {
        if (routeContainsEdge(route.path, edge)) {
          routeClass = index === 0 ? " is-route" : " is-route is-secondary-route";
        }
      });
      const hasCurve = Number.isFinite(edge.view?.controlX) && Number.isFinite(edge.view?.controlY);
      const line = hasCurve
        ? svgElement("path", {
          class: `graph-edge${routeClass}`,
          d: `M ${from.view.x} ${from.view.y} Q ${edge.view.controlX} ${edge.view.controlY} ${to.view.x} ${to.view.y}`,
          fill: "none",
        })
        : svgElement("line", {
          class: `graph-edge${routeClass}`,
          x1: from.view.x,
          y1: from.view.y,
          x2: to.view.x,
          y2: to.view.y,
        });
      const title = svgElement("title");
      title.textContent = `${edge.from} - ${edge.to}: ${edge.distanceMeters} m`;
      line.append(title);
      edgeLayer.append(line);

      appendText(edgeLayer, "text", `${edge.distanceMeters} m`, {
        class: "edge-label",
        x: edge.view?.labelX ?? (from.view.x + to.view.x) / 2,
        y: edge.view?.labelY ?? (from.view.y + to.view.y) / 2,
        "text-anchor": "middle",
      });
    }
    svg.append(edgeLayer);

    const occupiedBySlot = new Map();
    const slots = this.state?.slots;
    if (Array.isArray(slots)) {
      slots.forEach((slot) => {
        if (slot.occupied) occupiedBySlot.set(slot.slotId, slot.occupiedCardId);
      });
    }

    const nodeLayer = svgElement("g", { class: "node-layer" });
    for (const node of this.graph.nodes) {
      const group = svgElement("g", {
        class: "node",
        "data-node-type": node.type,
        "data-zone": node.zone,
        tabindex: "0",
        role: "img",
        "aria-label": `${node.id}, ${node.label}, ${node.type}, ${node.zone}`,
      });
      group.append(nodeShape(node));
      const title = svgElement("title");
      const occupant = occupiedBySlot.get(node.id);
      title.textContent = occupant
        ? `${node.label} - occupied by card ${occupant}`
        : `${node.label} - ${node.type}`;
      group.append(title);

      appendText(group, "text", node.id, {
        class: "node-label",
        x: node.view.x,
        y: node.view.y + 4,
        "text-anchor": "middle",
      });
      if (occupant) {
        group.append(svgElement("circle", {
          cx: node.view.x + 25,
          cy: node.view.y - 15,
          r: 5,
          fill: "var(--warning)",
          stroke: "var(--paper-raised)",
          "stroke-width": 2,
        }));
      }
      nodeLayer.append(group);
    }
    svg.append(nodeLayer);
    this.container.append(svg);
  }
}
