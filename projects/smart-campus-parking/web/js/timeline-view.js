function makeElement(name, className, text) {
  const element = document.createElement(name);
  if (className) element.className = className;
  if (text !== undefined) element.textContent = text;
  return element;
}

export class TimelineView {
  constructor(container, events, onSelect) {
    this.container = container;
    this.events = events;
    this.onSelect = onSelect;
    this.buttons = [];
    this.render();
  }

  render() {
    const list = makeElement("ol", "event-list");
    this.events.forEach((event, index) => {
      const item = makeElement("li");
      const button = makeElement("button");
      button.type = "button";
      button.dataset.eventIndex = String(index);
      button.setAttribute("aria-label", `Step ${event.logicalStep}: ${event.title}`);

      const sequence = makeElement("span", "event-index", String(event.sequence).padStart(2, "0"));
      const copy = makeElement("span", "event-copy");
      copy.append(
        makeElement("strong", "", event.title),
        makeElement("small", "", event.eventType),
      );
      button.append(sequence, copy);
      button.addEventListener("click", () => this.onSelect(index));
      item.append(button);
      list.append(item);
      this.buttons.push(button);
    });
    this.container.replaceChildren(list);
  }

  select(index) {
    this.buttons.forEach((button, buttonIndex) => {
      if (buttonIndex === index) button.setAttribute("aria-current", "step");
      else button.removeAttribute("aria-current");
    });
    const active = this.buttons[index];
    if (!active) return;

    const itemTop = active.offsetTop;
    const itemBottom = itemTop + active.offsetHeight;
    const viewportTop = this.container.scrollTop;
    const viewportBottom = viewportTop + this.container.clientHeight;
    if (itemTop < viewportTop) this.container.scrollTop = itemTop;
    else if (itemBottom > viewportBottom) this.container.scrollTop = itemBottom - this.container.clientHeight;
  }
}
