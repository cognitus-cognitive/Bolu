/**
 * Interactive Model Discovery Catalog Tab (search, filters, chips, Use Model, Copy ID).
 */

export class ModelsCatalogController {
  constructor({ onUseModel }) {
    this.models = [];
    this.active = {};
    this.onUseModel = onUseModel || (async () => {});
    this.filters = {
      search: "",
      task_type: "",
      capability: "",
      author: "",
      provider: "",
    };
    this._bindFilterEvents();
  }

  setCatalog(models, active) {
    this.models = Array.isArray(models) ? models : [];
    this.active = active || {};
    this._populateFilterDropdowns();
    this.render();
  }

  _populateFilterDropdowns() {
    const uniq = (arr) => [...new Set(arr.filter(Boolean))].sort();
    const fill = (id, label, items, current) => {
      const sel = document.getElementById(id);
      if (!sel) return;
      sel.innerHTML =
        `<option value="">${label}</option>` +
        items.map((x) => `<option value="${this._esc(x)}" ${x === current ? "selected" : ""}>${this._esc(x)}</option>`).join("");
    };

    fill("models-filter-task", "Task Types (All)", uniq(this.models.map((m) => m.task_type)), this.filters.task_type);
    fill(
      "models-filter-cap",
      "Capabilities (All)",
      uniq(this.models.flatMap((m) => m.capabilities || [])),
      this.filters.capability
    );
    fill("models-filter-author", "Authors (All)", uniq(this.models.map((m) => m.author)), this.filters.author);
    fill("models-filter-provider", "Providers (All)", uniq(this.models.map((m) => m.provider)), this.filters.provider);
  }

  _bindFilterEvents() {
    const s = document.getElementById("models-search-input");
    if (s) {
      s.addEventListener("input", () => {
        this.filters.search = s.value.trim().toLowerCase();
        this.render();
      });
    }
    const map = [
      ["models-filter-task", "task_type"],
      ["models-filter-cap", "capability"],
      ["models-filter-author", "author"],
      ["models-filter-provider", "provider"],
    ];
    map.forEach(([id, key]) => {
      const el = document.getElementById(id);
      if (el) {
        el.addEventListener("change", () => {
          this.filters[key] = el.value;
          this.render();
        });
      }
    });
  }

  _esc(str) {
    return String(str || "")
      .replace(/&/g, "&amp;")
      .replace(/</g, "&lt;")
      .replace(/>/g, "&gt;")
      .replace(/"/g, "&quot;");
  }

  _isModelActive(m) {
    if (m.target_slot === "video_engine") {
      return this.active.video_engine === m.engine_id;
    }
    return false;
  }

  render() {
    const filtered = this.models.filter((m) => {
      if (this.filters.task_type && m.task_type !== this.filters.task_type) return false;
      if (this.filters.author && m.author !== this.filters.author) return false;
      if (this.filters.provider && m.provider !== this.filters.provider) return false;
      if (this.filters.capability && !(m.capabilities || []).includes(this.filters.capability)) return false;
      if (this.filters.search) {
        const hay = `${m.id} ${m.name} ${m.author} ${m.description} ${m.provider} ${(m.capabilities || []).join(" ")}`.toLowerCase();
        if (!hay.includes(this.filters.search)) return false;
      }
      return true;
    });

    const countEl = document.getElementById("models-count-label");
    if (countEl) {
      countEl.textContent = `We found ${filtered.length} model${filtered.length === 1 ? "" : "s"}`;
    }

    // Active filter chips
    const chipsWrap = document.getElementById("models-active-chips");
    if (chipsWrap) {
      const chips = [];
      for (const [key, domId] of [
        ["task_type", "models-filter-task"],
        ["capability", "models-filter-cap"],
        ["author", "models-filter-author"],
        ["provider", "models-filter-provider"],
      ]) {
        if (this.filters[key]) {
          chips.push({ key, domId, value: this.filters[key] });
        }
      }
      chipsWrap.innerHTML = chips
        .map(
          (c) =>
            `<button class="filter-chip" data-clear-key="${c.key}" data-clear-dom="${c.domId}">${this._esc(c.value)} &times;</button>`
        )
        .join("");
      chipsWrap.querySelectorAll("[data-clear-key]").forEach((btn) => {
        btn.addEventListener("click", () => {
          this.filters[btn.dataset.clearKey] = "";
          const sel = document.getElementById(btn.dataset.clearDom);
          if (sel) sel.value = "";
          this.render();
        });
      });
    }

    const grid = document.getElementById("models-grid");
    if (!grid) return;

    if (!filtered.length) {
      grid.innerHTML = `<div class="muted" style="padding:16px;">No models match these filters. Clear a chip above to see all models.</div>`;
      return;
    }

    grid.innerHTML = filtered
      .map((m) => {
        const isActive = this._isModelActive(m);
        const caps = (m.capabilities || [])
          .map((c) => `<span class="cap-tag">${this._esc(c)}</span>`)
          .join("");
        return `
        <article class="model-card ${isActive ? "active-card" : ""}">
          <div class="model-card-head">
            <div class="model-icon" style="background:${this._esc(m.badge_color || "#3d7bc9")}">${this._esc(m.initials || "AI")}</div>
            <div class="model-titles">
              <div class="model-name">${this._esc(m.name)}</div>
              <div class="model-author">${this._esc(m.author)}</div>
            </div>
          </div>
          <p class="model-desc">${this._esc(m.description)}</p>
          <div class="model-tags">
            <span class="cap-tag cap-task">${this._esc(m.task_type)}</span>
            ${caps}
          </div>
          <div class="model-card-foot">
            <button class="btn btn-sm ${isActive ? "btn-primary" : "btn-accent"}" data-use-model="${this._esc(m.id)}">
              ${isActive ? "Active ✓" : "Use Model"}
            </button>
            <button class="btn btn-sm" data-copy-id="${this._esc(m.id)}">Copy ID</button>
          </div>
        </article>`;
      })
      .join("");

    grid.querySelectorAll("[data-use-model]").forEach((btn) => {
      btn.addEventListener("click", async () => {
        const model = this.models.find((x) => x.id === btn.dataset.useModel);
        if (model) {
          await this.onUseModel(model, btn);
        }
      });
    });

    grid.querySelectorAll("[data-copy-id]").forEach((btn) => {
      btn.addEventListener("click", async () => {
        const id = btn.dataset.copyId;
        try {
          await navigator.clipboard.writeText(id);
        } catch (_) {
          // ignore if clipboard permission blocked
        }
        const orig = btn.textContent;
        btn.textContent = "Copied ✓";
        setTimeout(() => (btn.textContent = orig), 1200);
      });
    });
  }
}
