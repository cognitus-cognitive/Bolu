import { api } from "./api.js";
import { Stage3DController } from "./stage3d.js";
import { SketchController } from "./sketch.js";
import { VoiceController } from "./voice.js";
import { ModelsCatalogController } from "./models.js";

const CLOUD_API_URL = "https://bolu.grrn.ng";
const MIN_WALLET_TOPUP_USD = 5.0;
const VIDEO_RATE_PER_SEC = 0.90;

const state = {
  accountEmail: localStorage.getItem("bolu_account_email") || "",
  accountName: localStorage.getItem("bolu_account_name") || "",
  licenseKey: localStorage.getItem("bolu_license_key") || "",
  walletBalanceUsd: 0.0,
  pendingOrderId: "",
  projectId: null,
  projects: [],
  scenes: [],
  sketches: [],
  voices: [],
  jobs: [],
  settings: {},
  activePollTimer: null,
  promptManuallyEdited: false,
  syncRequestSeq: 0,
  micTimerId: null,
};

let stage3d = null;
let sketchCtrl = null;
let voiceCtrl = null;
let modelsCtrl = null;

function $(id) {
  return document.getElementById(id);
}

function escapeHtml(str) {
  return String(str || "")
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;");
}

function setPromptManualMode(manual) {
  state.promptManuallyEdited = Boolean(manual);
  const btn = $("btn-sync-motion");
  if (!btn) return;
  btn.classList.add("btn-accent");
  btn.textContent = $("gen-input-kind").value === "sketch" ? "Sync → Sketch" : "Sync → 3D";
  btn.title = "Create & animate the 3D entities / Sketch automatically from your written prompt";
}

function formatEntitySummary() {
  if (!stage3d) return "";
  const total = stage3d.getTotalEntityCount();
  if (stage3d.crowdConfig && stage3d.crowdConfig.extraCount > 0) {
    return `${total} Entities (${stage3d.actors.length} Hero + ${stage3d.crowdConfig.extraCount} Crowd)`;
  }
  return total === 1 ? "1 Entity" : `${total} Entities`;
}

function estimateDurationSecFromPrompt(promptText) {
  const t = String(promptText || "").trim();
  if (!t) return 4;
  let explicitSec = 0;
  for (const m of t.matchAll(/\b(\d+(?:\.\d+)?)\s*(?:minutes?|mins?)\b/gi)) {
    explicitSec += parseFloat(m[1]) * 60;
  }
  for (const m of t.matchAll(/\b(\d+(?:\.\d+)?)\s*(?:seconds?|secs?)\b/gi)) {
    explicitSec += parseFloat(m[1]);
  }
  const words = t.split(/\s+/).filter(Boolean).length;
  const sceneCount = (t.match(/\b(?:SCENE\s*\d+|INT\.|EXT\.)\b/gi) || []).length;
  const wordBased = Math.max(4, Math.round(words / 2.6) + sceneCount * 4);
  const combined = explicitSec > 0 ? Math.max(explicitSec, Math.round(explicitSec + (words > 40 ? 12 : 0))) : wordBased;
  return Math.max(4, Math.min(300, Math.round(combined)));
}

function updateGenCostBadge() {
  const badge = $("gen-cost-badge");
  if (!badge) return;
  const eng = $("gen-video-engine") ? $("gen-video-engine").value : "bolu_cinema";
  if (eng === "storyboard_previz") {
    badge.textContent = "Offline Previz · FREE";
    return;
  }
  const sec = Math.max(1, Math.round(getEffectiveDurationSec()));
  const est = (sec * 0.90).toFixed(2);
  badge.textContent = `Est. ${sec}s · $${est} ($0.90/s · Voice/Pics FREE)`;
}

function getEffectiveDurationSec() {
  const unit = $("gen-duration-unit") ? $("gen-duration-unit").value : "sec";
  const promptText = $("gen-prompt") ? $("gen-prompt").value.trim() : "";
  if (unit === "auto") {
    const autoSec = estimateDurationSecFromPrompt(promptText);
    if ($("gen-duration")) {
      $("gen-duration").value = autoSec >= 60 ? Number((autoSec / 60).toFixed(1)) : autoSec;
      $("gen-duration").title = autoSec >= 60 ? `Auto: ${(autoSec / 60).toFixed(1)} min (${autoSec}s)` : `Auto: ${autoSec}s from prompt`;
    }
    return autoSec;
  }
  const raw = parseFloat(($("gen-duration") && $("gen-duration").value) || "4");
  const safe = Number.isFinite(raw) && raw > 0 ? raw : 4;
  if (unit === "min") {
    return Math.max(4, Math.min(300, Math.round(safe * 60)));
  }
  return Math.max(2, Math.min(300, safe));
}

async function syncSceneFromPrompt() {
  const promptText = $("gen-prompt").value.trim();
  if (!promptText) return;
  const charText = $("gen-character") ? $("gen-character").value.trim() : "";
  const dur = getEffectiveDurationSec();
  const inputKind = $("gen-input-kind").value;
  const reqSeq = ++state.syncRequestSeq;

  // Keep manual prompt mode locked so double/repeated Sync clicks ALWAYS work cleanly
  setPromptManualMode(true);

  if (stage3d) {
    stage3d.setDuration(dur, true);
    const kfs = stage3d.syncFromPrompt(promptText, charText);
    const summary = formatEntitySummary();
    if (inputKind === "stage_3d") {
      $("gen-frames-badge").textContent = `${summary} · ${kfs} KF`;
    }
    showHint("stage-play-hint", `Synced → ${summary} (${kfs} KFs playing)`);
  }
  if (inputKind === "sketch" && sketchCtrl) {
    const fCount = sketchCtrl.syncFromPrompt(promptText, charText);
    $("gen-frames-badge").textContent = `${fCount} Sketch Synced`;
    showHint("sketch-play-hint", `Synced prompt → ${fCount}-frame Sketch playing`);
  }

  // Refine asynchronously with Sunny AI choreography without erasing user text
  try {
    const res = await api.choreograph({
      prompt: promptText,
      character: charText,
      duration_sec: dur,
    });
    if (
      reqSeq === state.syncRequestSeq &&
      res &&
      res.ok &&
      res.plan &&
      stage3d &&
      $("gen-prompt").value.trim() === promptText
    ) {
      const aiKfs = stage3d.syncFromPrompt(promptText, charText, res.plan);
      const summary = formatEntitySummary();
      if ($("gen-input-kind").value === "stage_3d") {
        $("gen-frames-badge").textContent = `${summary} · ${aiKfs} KF`;
      }
      showHint("stage-play-hint", `Sunny AI choreographed ${summary} (${aiKfs} KFs)`);
    }
  } catch (_) {
    // Local multi-entity choreography already synced above
  }
}

function syncMotionPrompt(force = false) {
  const autoToggle = $("toggle-auto-transcribe");
  if (!force && (!autoToggle || !autoToggle.checked || state.promptManuallyEdited)) return;
  const charDesc = $("gen-character") ? $("gen-character").value.trim() : "";
  const inputKind = $("gen-input-kind").value;
  let text = "";
  if (inputKind === "sketch" && sketchCtrl) {
    text = sketchCtrl.transcribeMotion(charDesc);
  } else if (stage3d) {
    text = stage3d.transcribeMotion(charDesc);
  }
  if (text) {
    $("gen-prompt").value = text;
  }
}

function showHint(elId, msg) {
  const el = $(elId);
  if (!el) return;
  el.textContent = msg || "";
  if (msg) {
    clearTimeout(el._hideTimer);
    el._hideTimer = setTimeout(() => {
      if (el.textContent === msg) el.textContent = "";
    }, 4500);
  }
}

// --- Tabs & Resizable Splitters ---
function initTabsAndSplitters() {
  document.querySelectorAll(".tab-btn").forEach((btn) => {
    btn.addEventListener("click", () => {
      const target = btn.dataset.tab;
      document.querySelectorAll(".tab-btn").forEach((b) => b.classList.toggle("active", b === btn));
      document.querySelectorAll(".tab-pane").forEach((p) => {
        p.classList.toggle("active", p.id === `tab-${target}`);
      });
      if (target === "stage3d") {
        $("gen-input-kind").value = "stage_3d";
        if (stage3d) {
          $("gen-frames-badge").textContent = `${Math.max(1, stage3d.keyframes.length)} KF`;
          setTimeout(() => stage3d.resize(), 30);
        }
        setPromptManualMode(state.promptManuallyEdited);
        syncMotionPrompt();
      } else if (target === "sketch") {
        $("gen-input-kind").value = "sketch";
        if (sketchCtrl) {
          $("gen-frames-badge").textContent = `${sketchCtrl.frames.length} Frame(s)`;
        }
        setPromptManualMode(state.promptManuallyEdited);
        syncMotionPrompt();
      }
    });
  });

  document.querySelectorAll(".splitter").forEach((splitter) => {
    let dragging = false;
    let startX = 0;
    let targetPanel = null;
    let startWidth = 0;
    const isLeft = splitter.dataset.splitter === "left";

    splitter.addEventListener("pointerdown", (e) => {
      dragging = true;
      startX = e.clientX;
      targetPanel = isLeft ? splitter.previousElementSibling : splitter.nextElementSibling;
      startWidth = targetPanel.getBoundingClientRect().width;
      splitter.setPointerCapture(e.pointerId);
    });
    splitter.addEventListener("pointermove", (e) => {
      if (!dragging || !targetPanel) return;
      const delta = e.clientX - startX;
      const nextW = isLeft ? startWidth + delta : startWidth - delta;
      targetPanel.style.width = `${Math.max(180, Math.min(460, nextW))}px`;
      if (stage3d) stage3d.resize();
    });
    const stop = () => {
      dragging = false;
    };
    splitter.addEventListener("pointerup", stop);
    splitter.addEventListener("pointercancel", stop);
  });
}

// --- Data Refresh ---
async function refreshHealthAndSettings() {
  const [health, settingsRes, modelsRes] = await Promise.all([
    api.health(),
    api.getSettings(),
    api.listModels(),
  ]);
  state.settings = settingsRes.settings || {};

  $("health-pill").textContent = `${health.database.backend.toUpperCase()} · ${health.database.tables.length} tables`;
  const validEngines = new Set([
    "bolu_cinema",
    "bolu_sketch_cinema",
    "bolu_cinema_hd",
    "storyboard_previz",
  ]);
  const activeEngine = validEngines.has(state.settings.video_engine)
    ? state.settings.video_engine
    : "bolu_cinema";

  $("set-video-engine").value = activeEngine;
  $("gen-video-engine").value = activeEngine;
  if ($("diagnostics-pre")) $("diagnostics-pre").textContent = "";
  if (modelsCtrl) {
    modelsCtrl.setCatalog(modelsRes.models || [], { ...modelsRes.active, video_engine: activeEngine });
  }
}

async function refreshProjects() {
  const res = await api.listProjects();
  state.projects = res.projects || [];
  if (!state.projectId && state.projects.length > 0) {
    state.projectId = state.projects[0].id;
  }
  const sel = $("project-select");
  sel.innerHTML = state.projects
    .map((p) => `<option value="${p.id}" ${p.id === state.projectId ? "selected" : ""}>${escapeHtml(p.name)}</option>`)
    .join("");
}

async function refreshProjectAssets() {
  if (!state.projectId) return;
  const [scRes, skRes, voRes, jbRes] = await Promise.all([
    api.listScenes(state.projectId),
    api.listSketches(state.projectId),
    api.listVoices(state.projectId),
    api.listJobs(state.projectId),
  ]);
  state.scenes = scRes.scenes || [];
  state.sketches = skRes.sketches || [];
  state.voices = voRes.voices || [];
  state.jobs = jbRes.jobs || [];

  renderSavedScenes();
  renderSavedSketches();
  renderVoiceLists();
  renderJobsLibrary();
}

function renderSavedScenes() {
  const list = $("saved-scenes-list");
  if (!state.scenes.length) {
    list.innerHTML = `<div class="muted">No saved scenes yet.</div>`;
    return;
  }
  list.innerHTML = state.scenes
    .map(
      (s) => `
      <div class="mini-item" data-scene-id="${s.id}">
        <span>${escapeHtml(s.name)}</span>
        <span class="badge">Load</span>
      </div>`
    )
    .join("");
  list.querySelectorAll("[data-scene-id]").forEach((el) => {
    el.addEventListener("click", () => {
      const sc = state.scenes.find((x) => x.id === Number(el.dataset.sceneId));
      if (sc && stage3d) stage3d.loadScenePayload(sc);
    });
  });
}

function renderSavedSketches() {
  const list = $("saved-sketches-list");
  if (!state.sketches.length) {
    list.innerHTML = `<div class="muted">No saved sketches yet.</div>`;
    return;
  }
  list.innerHTML = state.sketches
    .map(
      (sk) => `
      <div class="mini-item" data-sketch-id="${sk.id}">
        <span>${escapeHtml(sk.name)}</span>
        <span class="mono muted">${JSON.parse(sk.frames_json || "[]").length}f · Load</span>
      </div>`
    )
    .join("");
  list.querySelectorAll("[data-sketch-id]").forEach((el) => {
    el.addEventListener("click", () => {
      const sk = state.sketches.find((x) => x.id === Number(el.dataset.sketchId));
      if (sk && sketchCtrl) sketchCtrl.loadSavedSketch(sk);
    });
  });
}

function renderVoiceLists() {
  const sel = $("gen-voice-select");
  const prevVal = sel.value;
  sel.innerHTML =
    `<option value="">None (Silent)</option>` +
    state.voices
      .map(
        (v) =>
          `<option value="${v.id}">${escapeHtml(v.name)} (${Number(v.duration_sec).toFixed(1)}s · 24kHz)</option>`
      )
      .join("");
  if (prevVal) sel.value = prevVal;

  const list = $("voice-tracks-list");
  if (!state.voices.length) {
    list.innerHTML = `<div class="muted">No voice tracks yet. Generate with Sunny or record from your microphone above.</div>`;
    return;
  }
  list.innerHTML = state.voices
    .map(
      (v) => `
      <div class="voice-row">
        <div>
          <strong>${escapeHtml(v.name)}</strong>
          <div class="muted mono">${escapeHtml(v.voice_profile)} · ${v.sample_rate} Hz · ${Number(v.duration_sec).toFixed(2)}s</div>
        </div>
        <audio controls src="${v.file_path}"></audio>
        <div style="display:flex;gap:6px;">
          <button class="btn btn-sm btn-accent" data-attach-voice="${v.id}">Attach to Video</button>
          <button class="btn btn-sm" data-del-voice="${v.id}">Delete</button>
        </div>
      </div>`
    )
    .join("");

  list.querySelectorAll("[data-attach-voice]").forEach((btn) => {
    btn.addEventListener("click", () => {
      $("gen-voice-select").value = btn.dataset.attachVoice;
      btn.textContent = "Attached ✓";
      setTimeout(() => (btn.textContent = "Attach to Video"), 1200);
    });
  });

  list.querySelectorAll("[data-del-voice]").forEach((btn) => {
    btn.addEventListener("click", async () => {
      if (!confirm("Delete this voice track?")) return;
      await api.deleteVoice(Number(btn.dataset.delVoice));
      await refreshProjectAssets();
    });
  });
}

function renderJobsLibrary() {
  const completedCount = state.jobs.filter((j) => j.status === "completed").length;
  $("clip-count-pill").textContent = String(completedCount);

  const grid = $("jobs-grid");
  if (!state.jobs.length) {
    grid.innerHTML = `<div class="muted" style="padding:12px;">No generated clips yet. Pose the 3D rig or draw a sketch and click Generate Video.</div>`;
    return;
  }

  grid.innerHTML = state.jobs
    .map((j) => {
      const thumb = j.thumbnail_path
        ? `<img src="${j.thumbnail_path}" alt="Clip #${j.id} preview" loading="lazy" />`
        : `<div class="job-thumb-empty">${j.status === "failed" ? "Render Failed" : "Rendering..."}</div>`;
      return `
      <div class="job-card" data-card-job="${j.id}">
        ${thumb}
        <div class="job-card-body">
          <div><strong>#${j.id} · ${escapeHtml(j.input_kind)}</strong> (${escapeHtml(j.status)})</div>
          <div class="muted job-prompt-clamp" title="${escapeHtml(j.prompt)}">${escapeHtml(j.prompt)}</div>
          <div class="mono muted">${escapeHtml(j.render_backend)} · ${Number(j.duration_sec).toFixed(1)}s</div>
          <div class="job-card-actions">
            ${
              j.output_video_path
                ? `<button class="btn btn-sm btn-primary" data-play-job="${j.id}">Play</button>
                   <a class="btn btn-sm" href="${j.output_video_path}" download>MP4</a>`
                : ""
            }
            <button class="btn btn-sm" data-del-job="${j.id}">Delete</button>
          </div>
        </div>
      </div>`;
    })
    .join("");

  grid.querySelectorAll("[data-card-job]").forEach((card) => {
    card.addEventListener("click", (e) => {
      if (e.target.closest("button, a")) return;
      const job = state.jobs.find((x) => x.id === Number(card.dataset.cardJob));
      if (job && job.output_video_path) {
        playClipInMonitor(job);
      }
    });
  });

  grid.querySelectorAll("[data-play-job]").forEach((btn) => {
    btn.addEventListener("click", (e) => {
      e.stopPropagation();
      const job = state.jobs.find((x) => x.id === Number(btn.dataset.playJob));
      if (job) playClipInMonitor(job);
    });
  });

  grid.querySelectorAll("[data-del-job]").forEach((btn) => {
    btn.addEventListener("click", async (e) => {
      e.stopPropagation();
      await api.deleteJob(Number(btn.dataset.delJob));
      await refreshProjectAssets();
    });
  });
}

function playClipInMonitor(job) {
  const player = $("library-video-player");
  player.src = job.output_video_path;
  player.play().catch(() => {});
  $("library-video-meta").textContent = `#${job.id} · ${job.render_backend} · Directed: ${job.directed_prompt}`;
}

function syncActorSelectorUI() {
  if (!stage3d || !$("actor-select")) return;
  const sel = $("actor-select");
  sel.innerHTML = stage3d.actors
    .map(
      (_, idx) =>
        `<option value="${idx}" ${idx === stage3d.selectedActorIdx ? "selected" : ""}>${escapeHtml(
          stage3d.getEntityLabel(idx)
        )}</option>`
    )
    .join("");
  if ($("btn-del-actor")) {
    $("btn-del-actor").disabled = stage3d.actors.length <= 1;
  }
}

// --- 3D Stage Wiring ---
function initStage3DUI() {
  stage3d = new Stage3DController($("three-viewport"), (ev) => {
    if (!stage3d) return;
    if (ev.type === "joint_selected") {
      $("joint-select").value = ev.joint;
      $("selected-joint-badge").textContent = `${stage3d.getEntityLabel(stage3d.selectedActorIdx)} · ${ev.joint}`;
      syncInspectorFromStage();
    } else if (ev.type === "actors_changed" || ev.type === "actor_selected") {
      syncActorSelectorUI();
      $("selected-joint-badge").textContent = `${stage3d.getEntityLabel(stage3d.selectedActorIdx)} · ${stage3d.selectedJoint}`;
      syncInspectorFromStage();
    } else if (ev.type === "pose_changed") {
      syncInspectorFromStage();
      setPromptManualMode(false);
      if ($("gen-input-kind").value === "stage_3d") syncMotionPrompt();
    } else if (ev.type === "keyframes_changed") {
      renderKeyframeMarkers();
      if (!ev.skipTranscribe) {
        setPromptManualMode(false);
      }
      if ($("gen-input-kind").value === "stage_3d") {
        $("gen-frames-badge").textContent = `${Math.max(1, stage3d.keyframes.length)} KF`;
        if (!ev.skipTranscribe) syncMotionPrompt();
      }
    } else if (ev.type === "time_tick") {
      $("kf-scrubber").value = ev.time.toFixed(2);
      updateTimeReadout();
      syncInspectorFromStage();
    } else if (ev.type === "play_changed") {
      $("btn-play-anim").textContent = ev.isPlaying ? "Pause" : "Play";
      if (!ev.isPlaying && $("gen-input-kind").value === "stage_3d") {
        syncMotionPrompt();
      }
    } else if (ev.type === "play_cycle_end") {
      if ($("gen-input-kind").value === "stage_3d") syncMotionPrompt();
    } else if (ev.type === "play_hint") {
      showHint("stage-play-hint", ev.message);
    }
  });

  const jointSel = $("joint-select");
  jointSel.innerHTML = stage3d
    .getJointOptions()
    .map((o) => `<option value="${o.id}">${o.label}</option>`)
    .join("");
  jointSel.value = "head";
  jointSel.addEventListener("change", () => stage3d.selectJoint(jointSel.value));

  $("actor-select").addEventListener("change", (e) => {
    stage3d.selectActor(Number(e.target.value), true);
  });
  $("btn-add-actor").addEventListener("click", () => {
    const kind = $("actor-kind-select") ? $("actor-kind-select").value : "human";
    stage3d.addActor(kind);
  });
  $("btn-del-actor").addEventListener("click", () => {
    stage3d.removeLastActor();
  });
  $("btn-reset-camera").addEventListener("click", () => stage3d.resetCamera());
  $("actor-color").addEventListener("input", (e) => stage3d.setActorColor(e.target.value));
  $("toggle-joints").addEventListener("change", (e) => stage3d.setShowJoints(e.target.checked));

  ["root-px", "root-py", "root-pz", "root-rx", "root-ry", "root-sc"].forEach((id) => {
    $(id).addEventListener("input", () => {
      stage3d.setRootTransform({
        px: parseFloat($("root-px").value),
        py: parseFloat($("root-py").value),
        pz: parseFloat($("root-pz").value),
        rx: parseFloat($("root-rx").value),
        ry: parseFloat($("root-ry").value),
        sc: parseFloat($("root-sc").value),
      });
      syncInspectorFromStage();
    });
    $(id).addEventListener("change", () => stage3d.commitPoseEdit());
  });

  ["joint-rx", "joint-ry", "joint-rz"].forEach((id) => {
    $(id).addEventListener("input", () => {
      stage3d.setJointRotationDeg(
        stage3d.selectedJoint,
        parseFloat($("joint-rx").value),
        parseFloat($("joint-ry").value),
        parseFloat($("joint-rz").value)
      );
      syncInspectorFromStage();
    });
    $(id).addEventListener("change", () => stage3d.commitPoseEdit());
  });

  $("toggle-auto-kf").addEventListener("change", (e) => {
    stage3d.autoKeyframe = e.target.checked;
  });
  $("toggle-3d-loop").addEventListener("change", (e) => {
    stage3d.loopPlayback = e.target.checked;
  });

  $("btn-add-keyframe").addEventListener("click", () => stage3d.addKeyframe());
  $("btn-del-keyframe").addEventListener("click", () => stage3d.deleteKeyframeAtCurrentTime());
  $("btn-play-anim").addEventListener("click", () => {
    $("stage-play-hint").textContent = "";
    stage3d.togglePlay();
  });
  $("kf-scrubber").addEventListener("input", (e) => {
    stage3d.seekToTime(parseFloat(e.target.value));
    updateTimeReadout();
    syncInspectorFromStage();
  });

  $("btn-save-scene").addEventListener("click", async () => {
    const name = prompt("Scene name:", `3D Stage ${state.scenes.length + 1}`);
    if (!name) return;
    await api.saveScene({
      project_id: state.projectId,
      name,
      preview_png: stage3d.captureStillPng(),
      ...stage3d.exportScenePayload(),
    });
    await refreshProjectAssets();
  });

  $("btn-capture-stage").addEventListener("click", () => {
    $("gen-input-kind").value = "stage_3d";
    $("gen-frames-badge").textContent = `${Math.max(1, stage3d.keyframes.length)} KF Captured`;
    triggerGenerate("stage_3d");
  });

  syncActorSelectorUI();
  syncInspectorFromStage();
  renderKeyframeMarkers();
}

function syncInspectorFromStage() {
  if (!stage3d) return;
  const r = stage3d.getRootTransform();
  if (stage3d.suitMat && $("actor-color")) {
    $("actor-color").value = "#" + stage3d.suitMat.color.getHexString();
  }
  $("root-px").value = r.px;
  $("val-root-px").textContent = r.px.toFixed(2);
  $("root-py").value = r.py;
  $("val-root-py").textContent = r.py.toFixed(2);
  $("root-pz").value = r.pz;
  $("val-root-pz").textContent = r.pz.toFixed(2);
  $("root-rx").value = r.rx || 0;
  $("val-root-rx").textContent = `${r.rx || 0}°`;
  $("root-ry").value = r.ry;
  $("val-root-ry").textContent = `${r.ry}°`;
  $("root-sc").value = r.sc;
  $("val-root-sc").textContent = r.sc.toFixed(2);

  const [rx, ry, rz] = stage3d.getJointRotationDeg();
  $("joint-rx").value = rx;
  $("val-joint-rx").textContent = `${rx}°`;
  $("joint-ry").value = ry;
  $("val-joint-ry").textContent = `${ry}°`;
  $("joint-rz").value = rz;
  $("val-joint-rz").textContent = `${rz}°`;
}

function updateTimeReadout() {
  if (!stage3d) return;
  $("kf-time-readout").textContent = `${stage3d.currentTime.toFixed(2)}s / ${stage3d.durationSec.toFixed(2)}s (${stage3d.keyframes.length} KF)`;
}

function renderKeyframeMarkers() {
  if (!stage3d) return;
  $("kf-scrubber").max = stage3d.durationSec;
  updateTimeReadout();
  const wrap = $("kf-markers");
  wrap.innerHTML = stage3d.keyframes
    .map(
      (kf) =>
        `<span class="kf-dot" data-kf-time="${kf.time}" title="${kf.time.toFixed(2)}s" style="left:${(kf.time / stage3d.durationSec) * 100}%"></span>`
    )
    .join("");
  wrap.querySelectorAll("[data-kf-time]").forEach((dot) => {
    dot.addEventListener("click", () => {
      stage3d.seekToTime(parseFloat(dot.dataset.kfTime));
      $("kf-scrubber").value = stage3d.currentTime.toFixed(2);
      updateTimeReadout();
      syncInspectorFromStage();
    });
  });
}

// --- Sketch Wiring ---
function initSketchUI() {
  sketchCtrl = new SketchController(
    $("sketch-canvas"),
    (ev) => {
      if (!sketchCtrl) return;
      renderSketchStrip();
      if (ev && ev.type === "play_changed") {
        $("btn-sketch-play").textContent = ev.isPlaying ? "Pause" : "Play";
        if (!ev.isPlaying && $("gen-input-kind").value === "sketch") {
          syncMotionPrompt();
        }
      } else if (ev && ev.type === "play_cycle_end") {
        if ($("gen-input-kind").value === "sketch") syncMotionPrompt();
      } else if (ev && ev.type === "play_hint") {
        showHint("sketch-play-hint", ev.message);
      } else {
        if (!ev || !ev.skipTranscribe) {
          setPromptManualMode(false);
        }
        if ($("gen-input-kind").value === "sketch") {
          $("gen-frames-badge").textContent = `${sketchCtrl.frames.length} Frame(s)`;
          if (!ev || !ev.skipTranscribe) syncMotionPrompt();
        }
      }
    },
    $("sketch-overlay-canvas")
  );

  document.querySelectorAll(".sketch-tool").forEach((btn) => {
    btn.addEventListener("click", () => {
      document.querySelectorAll(".sketch-tool").forEach((b) => b.classList.toggle("active", b === btn));
      sketchCtrl.tool = btn.dataset.tool;
    });
  });

  $("sketch-color").addEventListener("input", (e) => (sketchCtrl.color = e.target.value));
  document.querySelectorAll(".swatch").forEach((sw) => {
    sw.addEventListener("click", () => {
      sketchCtrl.color = sw.dataset.color;
      $("sketch-color").value = sw.dataset.color;
    });
  });
  $("sketch-size").addEventListener("input", (e) => {
    sketchCtrl.size = Number(e.target.value);
    $("sketch-size-val").textContent = `${sketchCtrl.size}px`;
  });

  $("btn-sketch-undo").addEventListener("click", () => sketchCtrl.undo());
  $("btn-sketch-redo").addEventListener("click", () => sketchCtrl.redo());
  $("btn-sketch-sample").addEventListener("click", () => sketchCtrl.drawSampleScene());
  $("btn-sketch-clear").addEventListener("click", () => sketchCtrl.clearCurrent());
  $("toggle-sketch-grid").addEventListener("change", (e) => sketchCtrl.setShowGrid(e.target.checked));
  $("toggle-onion-skin").addEventListener("change", (e) => sketchCtrl.setOnionSkin(e.target.checked));
  $("btn-sketch-add-frame").addEventListener("click", () => sketchCtrl.addFrame());
  $("btn-sketch-dup-frame").addEventListener("click", () => sketchCtrl.duplicateFrame());
  $("btn-sketch-del-frame").addEventListener("click", () => sketchCtrl.deleteFrame());
  $("btn-sketch-play").addEventListener("click", () => {
    $("sketch-play-hint").textContent = "";
    sketchCtrl.togglePlay();
  });
  $("sketch-fps").addEventListener("change", (e) => sketchCtrl.setFps(e.target.value));
  $("sketch-import-file").addEventListener("change", (e) => {
    if (e.target.files[0]) sketchCtrl.importImageFile(e.target.files[0]);
  });

  $("btn-save-sketch").addEventListener("click", async () => {
    const name = prompt("Sketch name:", `Storyboard ${state.sketches.length + 1}`);
    if (!name) return;
    const frames = await sketchCtrl.exportFrames();
    await api.saveSketch({
      project_id: state.projectId,
      name,
      frames,
    });
    await refreshProjectAssets();
  });

  $("btn-send-sketch").addEventListener("click", () => {
    $("gen-input-kind").value = "sketch";
    $("gen-frames-badge").textContent = `${sketchCtrl.frames.length} Frame(s)`;
    syncMotionPrompt();
    triggerGenerate("sketch");
  });

  renderSketchStrip();
}

function renderSketchStrip() {
  if (!sketchCtrl) return;
  $("sketch-frame-badge").textContent = `Frame ${sketchCtrl.currentIndex + 1} / ${sketchCtrl.frames.length}`;
  const strip = $("sketch-frame-strip");
  strip.innerHTML = sketchCtrl.frames
    .map(
      (src, idx) => `
      <div class="frame-thumb ${idx === sketchCtrl.currentIndex ? "active" : ""}" data-frame-idx="${idx}">
        <img src="${src}" alt="Frame ${idx + 1}" />
        <div>F${idx + 1}</div>
      </div>`
    )
    .join("");
  strip.querySelectorAll("[data-frame-idx]").forEach((el) => {
    el.addEventListener("click", () => sketchCtrl.selectFrame(Number(el.dataset.frameIdx)));
  });
}

// --- Voice Wiring ---
function updateVoiceLengthHint() {
  const ta = $("voice-script");
  const hint = $("voice-length-hint");
  if (!ta || !hint) return;
  const words = ta.value.trim() ? ta.value.trim().split(/\s+/).length : 0;
  const estSec = Math.max(1, Math.round(words / 2.4));
  hint.textContent = `${words} words · ~${estSec}s (auto-chunked for long narration)`;
}

function initVoiceUI() {
  voiceCtrl = new VoiceController(async (newVoice) => {
    await refreshProjectAssets();
    if (newVoice && newVoice.id) {
      $("gen-voice-select").value = String(newVoice.id);
    }
  });

  $("voice-script").addEventListener("input", updateVoiceLengthHint);
  updateVoiceLengthHint();

  $("btn-gen-sunny-voice").addEventListener("click", async () => {
    const btn = $("btn-gen-sunny-voice");
    btn.disabled = true;
    btn.textContent = "Synthesizing with Sunny (24 kHz)...";
    try {
      await voiceCtrl.synthesizeSunny({
        projectId: state.projectId,
        name: $("voice-name").value.trim() || "Sunny Line",
        text: $("voice-script").value,
        voiceProfile: $("voice-profile").value,
      });
    } catch (err) {
      alert(`Voice synthesis error: ${err.message}`);
    } finally {
      btn.disabled = false;
      btn.textContent = "Generate Sunny Voice (24 kHz WAV)";
    }
  });

  $("btn-mic-start").addEventListener("click", async () => {
    try {
      const startTs = Date.now();
      await voiceCtrl.startRecording((msg) => ($("mic-status").textContent = msg));
      if (state.micTimerId) clearInterval(state.micTimerId);
      state.micTimerId = setInterval(() => {
        const s = Math.floor((Date.now() - startTs) / 1000);
        const mm = String(Math.floor(s / 60)).padStart(2, "0");
        const ss = String(s % 60).padStart(2, "0");
        $("mic-status").textContent = `Recording ${mm}:${ss}`;
      }, 250);
      $("btn-mic-start").disabled = true;
      $("btn-mic-stop").disabled = false;
    } catch (err) {
      $("mic-status").textContent = err.message;
    }
  });

  $("btn-mic-stop").addEventListener("click", async () => {
    if (state.micTimerId) {
      clearInterval(state.micTimerId);
      state.micTimerId = null;
    }
    $("btn-mic-stop").disabled = true;
    try {
      await voiceCtrl.stopAndUpload({
        projectId: state.projectId,
        name: $("mic-name").value.trim() || "Mic Voiceover",
        onStatus: (msg) => ($("mic-status").textContent = msg),
      });
    } catch (err) {
      $("mic-status").textContent = `Error: ${err.message}`;
    } finally {
      $("btn-mic-start").disabled = false;
    }
  });
}

// --- Video Generation & Polling ---
async function triggerGenerate(overrideKind) {
  const inputKind = overrideKind || $("gen-input-kind").value;
  const videoEngine = $("gen-video-engine").value;
  const effectiveSec = getEffectiveDurationSec();

  // Enforce In-App Wallet balance ($0.90/sec) for Paid AI Video before rendering
  if (videoEngine !== "storyboard_previz") {
    const neededUsd = Number((Math.max(1, Math.min(15, Math.round(effectiveSec))) * VIDEO_RATE_PER_SEC).toFixed(2));
    if (state.accountEmail) {
      await refreshWalletBalance();
    }
    if (!state.accountEmail || state.walletBalanceUsd < neededUsd) {
      const bar = $("job-progress-bar");
      const fill = $("job-progress-fill");
      bar.classList.remove("hidden");
      bar.classList.add("error");
      fill.style.width = "100%";
      $("job-progress-text").textContent = `Your credit is low, fund your wallet. (Balance: $${state.walletBalanceUsd.toFixed(2)}, needed: $${neededUsd.toFixed(2)} @ $0.90/sec — min funding $5.00)`;
      $("job-error-actions").classList.remove("hidden");
      return;
    }
  }

  let framesB64 = [];
  if (inputKind === "stage_3d" && stage3d) {
    framesB64 = stage3d.captureAnimationFrames(10);
  } else if (sketchCtrl) {
    framesB64 = await sketchCtrl.exportFrames();
  }

  $("gen-frames-badge").textContent = `${framesB64.length} Frame(s)`;
  const bar = $("job-progress-bar");
  const fill = $("job-progress-fill");
  const genBtn = $("btn-generate-video");
  bar.classList.remove("hidden", "error");
  fill.classList.remove("error");
  $("btn-open-latest-clip").classList.add("hidden");
  $("job-error-actions").classList.add("hidden");
  fill.style.width = "6%";
  $("job-progress-text").textContent = "Sending shot to Bolu Cloud AI...";
  if (genBtn) genBtn.disabled = true;

  try {
    const res = await api.generateVideo({
      project_id: state.projectId,
      input_kind: inputKind,
      prompt: $("gen-prompt").value.trim(),
      video_engine: $("gen-video-engine").value,
      aspect_ratio: $("gen-aspect").value,
      duration_sec: getEffectiveDurationSec(),
      voice_track_id: $("gen-voice-select").value || null,
      frames_b64: framesB64,
    });
    pollJob(res.job.id, inputKind);
  } catch (err) {
    bar.classList.add("error");
    fill.classList.add("error");
    fill.style.width = "100%";
    $("job-progress-text").textContent = `Generate error: ${err.message}`;
    if (genBtn) genBtn.disabled = false;
  }
}

function pollJob(jobId, inputKind) {
  if (state.activePollTimer) clearInterval(state.activePollTimer);
  const genBtn = $("btn-generate-video");
  state.activePollTimer = setInterval(async () => {
    try {
      const { job } = await api.getJob(jobId);
      const bar = $("job-progress-bar");
      const fill = $("job-progress-fill");
      fill.style.width = `${job.progress || 0}%`;
      $("job-progress-text").textContent = `[${job.progress}%] ${job.status_message}`;
      if (job.status === "completed" || job.status === "failed") {
        clearInterval(state.activePollTimer);
        state.activePollTimer = null;
        if (genBtn) genBtn.disabled = false;
        await refreshProjectAssets();
        if (job.status === "completed") {
          $("btn-open-latest-clip").classList.remove("hidden");
          $("btn-open-latest-clip").onclick = () => {
            document.querySelector('[data-tab="library"]').click();
            playClipInMonitor(job);
          };
        } else {
          bar.classList.add("error");
          fill.classList.add("error");
          fill.style.width = "100%";
          $("job-progress-text").textContent = `Render Note: ${job.error_message || job.status_message}`;
          $("job-error-actions").classList.remove("hidden");
          $("btn-err-previz").onclick = () => {
            $("gen-video-engine").value = "storyboard_previz";
            triggerGenerate(inputKind || $("gen-input-kind").value);
          };
        }
      }
    } catch (err) {
      clearInterval(state.activePollTimer);
      state.activePollTimer = null;
      if (genBtn) genBtn.disabled = false;
      $("job-progress-text").textContent = `Polling error: ${err.message}`;
    }
  }, 450);
}

function initPicturesUI() {
  const gallery = [];
  const renderGallery = () => {
    const el = $("pic-gallery");
    if (!el) return;
    if (!gallery.length) {
      el.innerHTML = `<div class="muted">No pictures generated yet. Enter a prompt above and click Generate Free AI Picture.</div>`;
      return;
    }
    el.innerHTML = gallery
      .map(
        (item, idx) => `
        <div class="job-card" style="padding:8px;">
          <img src="${item.url}" alt="AI Picture" style="width:100%;height:130px;object-fit:cover;border-radius:6px;" />
          <div class="muted" style="font-size:11px;margin:6px 0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;" title="${escapeHtml(item.prompt)}">${escapeHtml(item.prompt)}</div>
          <div class="btn-row">
            <a class="btn btn-sm btn-primary" href="${item.url}" download="bolu_pic_${idx + 1}.png">Save</a>
            <button class="btn btn-sm" data-del-pic="${idx}">Delete</button>
          </div>
        </div>`
      )
      .join("");
    el.querySelectorAll("[data-del-pic]").forEach((btn) => {
      btn.addEventListener("click", () => {
        const i = Number(btn.dataset.delPic);
        if (gallery[i]) URL.revokeObjectURL(gallery[i].url);
        gallery.splice(i, 1);
        renderGallery();
      });
    });
  };

  if ($("btn-pic-clear-all")) {
    $("btn-pic-clear-all").addEventListener("click", () => {
      while (gallery.length) URL.revokeObjectURL(gallery.pop().url);
      renderGallery();
    });
  }

  if ($("btn-gen-free-picture")) {
    $("btn-gen-free-picture").addEventListener("click", async () => {
      const prompt = ($("pic-prompt").value || "").trim();
      if (!prompt) {
        $("pic-status").textContent = "Enter a prompt first.";
        return;
      }
      const btn = $("btn-gen-free-picture");
      btn.disabled = true;
      $("pic-status").textContent = "Generating FREE AI Picture...";
      try {
        const res = await fetch(`${CLOUD_API_URL}/v1/cinema/frame`, {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify({
            prompt,
            style: $("pic-style").value,
            aspect_ratio: $("pic-aspect").value,
          }),
        });
        if (!res.ok) {
          const errTxt = await res.text();
          throw new Error(errTxt.slice(0, 200));
        }
        const blob = await res.blob();
        const url = URL.createObjectURL(blob);
        $("pic-preview-wrap").innerHTML = `<img src="${url}" alt="Generated Picture" style="width:100%;max-height:360px;object-fit:contain;" />`;
        const dl = $("btn-pic-download");
        if (dl) {
          dl.href = url;
          dl.classList.remove("hidden");
        }
        gallery.unshift({ url, prompt });
        renderGallery();
        $("pic-status").textContent = "Done · FREE ($0.00)";
      } catch (err) {
        $("pic-status").textContent = `Error: ${err.message}`;
      } finally {
        btn.disabled = false;
      }
    });
  }
  const openAndGenerateFreePic = () => {
    const dockPrompt = ($("gen-prompt") && $("gen-prompt").value || "").trim();
    if (dockPrompt && $("pic-prompt")) $("pic-prompt").value = dockPrompt;
    if ($("gen-aspect") && $("pic-aspect")) $("pic-aspect").value = $("gen-aspect").value;
    const tabBtn = document.querySelector('[data-tab="pictures"]');
    if (tabBtn) tabBtn.click();
    if (dockPrompt && $("btn-gen-free-picture")) $("btn-gen-free-picture").click();
  };
  if ($("btn-dock-free-picture")) $("btn-dock-free-picture").addEventListener("click", openAndGenerateFreePic);
  if ($("btn-err-free-pic")) $("btn-err-free-pic").addEventListener("click", openAndGenerateFreePic);

  renderGallery();
}

// --- Account Registration, Sign-In & In-App Wallet ($5+ min via Square) ---
function updateWalletUI() {
  const pill = $("wallet-pill");
  if (pill) {
    pill.textContent = state.accountEmail
      ? `Wallet: $${state.walletBalanceUsd.toFixed(2)}`
      : "Sign In · Wallet: $0.00";
  }
  const balEl = $("wallet-balance-display");
  if (balEl) balEl.textContent = `$${state.walletBalanceUsd.toFixed(2)}`;
  const signedIn = Boolean(state.accountEmail);
  if ($("auth-signed-out-box")) $("auth-signed-out-box").classList.toggle("hidden", signedIn);
  if ($("auth-signed-in-box")) $("auth-signed-in-box").classList.toggle("hidden", !signedIn);
  if ($("auth-user-label") && signedIn) {
    $("auth-user-label").textContent = `${state.accountName || state.accountEmail} (${state.accountEmail})`;
  }
}

async function refreshWalletBalance() {
  if (!state.accountEmail) {
    state.walletBalanceUsd = 0.0;
    updateWalletUI();
    return;
  }
  try {
    const res = await fetch(`${CLOUD_API_URL}/v1/wallet/balance`, {
      headers: { "X-Bolu-Account": state.accountEmail, ...(state.licenseKey ? { "X-Bolu-License": state.licenseKey } : {}) },
    });
    const data = await res.json();
    if (res.ok && typeof data.balance_usd === "number") {
      state.walletBalanceUsd = data.balance_usd;
    }
  } catch (_) {}
  updateWalletUI();
}

function initAccountAndWalletUI() {
  const setMsg = (msg) => {
    if ($("auth-wallet-msg")) $("auth-wallet-msg").textContent = msg;
  };

  if ($("wallet-pill")) {
    $("wallet-pill").addEventListener("click", () => {
      const btn = document.querySelector('[data-tab="settings"]');
      if (btn) btn.click();
    });
  }
  if ($("btn-err-fund-wallet")) {
    $("btn-err-fund-wallet").addEventListener("click", () => {
      const btn = document.querySelector('[data-tab="settings"]');
      if (btn) btn.click();
    });
  }

  document.querySelectorAll(".wallet-preset").forEach((b) => {
    b.addEventListener("click", () => {
      if ($("wallet-topup-amount")) $("wallet-topup-amount").value = b.dataset.amt;
    });
  });

  if ($("btn-auth-register")) {
    $("btn-auth-register").addEventListener("click", async () => {
      const email = ($("auth-email").value || "").trim();
      const display_name = ($("auth-name").value || "").trim();
      const password = $("auth-password").value || "";
      setMsg("Registering account...");
      try {
        const res = await fetch(`${CLOUD_API_URL}/v1/auth/register`, {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify({ email, display_name, password }),
        });
        const data = await res.json();
        if (!res.ok) throw new Error(data.error || "Registration failed");
        state.accountEmail = data.user.email;
        state.accountName = data.user.display_name || data.user.email;
        state.walletBalanceUsd = Number(data.user.wallet_balance_usd || 0);
        localStorage.setItem("bolu_account_email", state.accountEmail);
        localStorage.setItem("bolu_account_name", state.accountName);
        updateWalletUI();
        setMsg("Account registered! Sunny Voice & AI Pictures are FREE. Fund your wallet ($5 min) for paid AI Video ($0.90/sec).");
      } catch (err) {
        setMsg(`Error: ${err.message}`);
      }
    });
  }

  if ($("btn-auth-login")) {
    $("btn-auth-login").addEventListener("click", async () => {
      const email = ($("auth-email").value || "").trim();
      const password = $("auth-password").value || "";
      setMsg("Signing in...");
      try {
        const res = await fetch(`${CLOUD_API_URL}/v1/auth/login`, {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify({ email, password }),
        });
        const data = await res.json();
        if (!res.ok) throw new Error(data.error || "Sign-in failed");
        state.accountEmail = data.user.email;
        state.accountName = data.user.display_name || data.user.email;
        state.licenseKey = data.user.license_key || "";
        state.walletBalanceUsd = Number(data.user.wallet_balance_usd || 0);
        localStorage.setItem("bolu_account_email", state.accountEmail);
        localStorage.setItem("bolu_account_name", state.accountName);
        localStorage.setItem("bolu_license_key", state.licenseKey);
        updateWalletUI();
        setMsg(`Signed in! Wallet balance: $${state.walletBalanceUsd.toFixed(2)}`);
      } catch (err) {
        setMsg(`Error: ${err.message}`);
      }
    });
  }

  if ($("btn-auth-forgot-toggle")) {
    $("btn-auth-forgot-toggle").addEventListener("click", () => {
      const box = $("auth-forgot-box");
      if (box) {
        box.classList.toggle("hidden");
        if (!box.classList.contains("hidden") && $("auth-email") && $("reset-email") && !$("reset-email").value) {
          $("reset-email").value = $("auth-email").value.trim();
        }
      }
    });
  }

  if ($("btn-reset-send")) {
    $("btn-reset-send").addEventListener("click", async () => {
      const email = ($("reset-email").value || "").trim();
      setMsg("Requesting password reset code...");
      try {
        const res = await fetch(`${CLOUD_API_URL}/v1/auth/forgot-password`, {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify({ email }),
        });
        const data = await res.json();
        if (!res.ok) throw new Error(data.error || "Could not send reset code");
        if (data.reset_code && $("reset-code")) {
          $("reset-code").value = data.reset_code;
          setMsg(`Reset code generated: ${data.reset_code} (valid 15 min). Enter your new password and click Reset Password.`);
        } else {
          setMsg(data.message || "Reset code sent to your email.");
        }
      } catch (err) {
        setMsg(`Error: ${err.message}`);
      }
    });
  }

  if ($("btn-reset-confirm")) {
    $("btn-reset-confirm").addEventListener("click", async () => {
      const email = ($("reset-email").value || "").trim();
      const code = ($("reset-code").value || "").trim();
      const new_password = $("reset-new-password").value || "";
      setMsg("Updating password...");
      try {
        const res = await fetch(`${CLOUD_API_URL}/v1/auth/reset-password`, {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify({ email, code, new_password }),
        });
        const data = await res.json();
        if (!res.ok) throw new Error(data.error || "Password reset failed");
        if ($("auth-forgot-box")) $("auth-forgot-box").classList.add("hidden");
        if ($("auth-email")) $("auth-email").value = email;
        if ($("auth-password")) $("auth-password").value = "";
        setMsg(data.message || "Password reset! Sign in with your new password.");
      } catch (err) {
        setMsg(`Error: ${err.message}`);
      }
    });
  }

  if ($("btn-auth-logout")) {
    $("btn-auth-logout").addEventListener("click", () => {
      state.accountEmail = "";
      state.accountName = "";
      state.licenseKey = "";
      state.walletBalanceUsd = 0.0;
      localStorage.removeItem("bolu_account_email");
      localStorage.removeItem("bolu_account_name");
      localStorage.removeItem("bolu_license_key");
      updateWalletUI();
      setMsg("Signed out.");
    });
  }

  if ($("btn-wallet-refresh")) {
    $("btn-wallet-refresh").addEventListener("click", refreshWalletBalance);
  }

  const startSquareCheckout = async (kind, amountUsd) => {
    if (!state.accountEmail) {
      setMsg("Please register or sign in first.");
      return;
    }
    if (kind === "topup" && (!Number.isFinite(amountUsd) || amountUsd < MIN_WALLET_TOPUP_USD)) {
      setMsg("Minimum wallet funding amount is $5.00 per payment.");
      return;
    }
    setMsg("Creating Square Checkout link...");
    try {
      const res = await fetch(`${CLOUD_API_URL}/v1/billing/checkout`, {
        method: "POST",
        headers: { "Content-Type": "application/json", "X-Bolu-Account": state.accountEmail },
        body: JSON.stringify({
          kind,
          amount_usd: amountUsd,
          customer_email: state.accountEmail,
          license_key: state.licenseKey,
        }),
      });
      const data = await res.json();
      if (!res.ok || !data.checkout_url) throw new Error(data.error || "Checkout failed");
      state.pendingOrderId = data.order_id || "";
      if ($("wallet-order-id")) $("wallet-order-id").value = state.pendingOrderId;
      if ($("wallet-pending-box")) $("wallet-pending-box").classList.remove("hidden");
      window.open(data.checkout_url, "_blank", "noopener");
      setMsg(`Opened Square Checkout ($${Number(data.amount_usd).toFixed(2)}). After paying, click "Confirm Payment".`);
    } catch (err) {
      setMsg(`Checkout error: ${err.message}`);
    }
  };

  if ($("btn-wallet-fund")) {
    $("btn-wallet-fund").addEventListener("click", () => {
      const amt = parseFloat(($("wallet-topup-amount") && $("wallet-topup-amount").value) || "5");
      startSquareCheckout("topup", amt);
    });
  }

  if ($("btn-sub-yearly")) {
    $("btn-sub-yearly").addEventListener("click", () => startSquareCheckout("subscription", 25));
  }

  if ($("btn-wallet-confirm")) {
    $("btn-wallet-confirm").addEventListener("click", async () => {
      const orderId = ($("wallet-order-id").value || state.pendingOrderId || "").trim();
      if (!orderId) return;
      setMsg("Confirming Square payment...");
      try {
        const res = await fetch(`${CLOUD_API_URL}/v1/billing/confirm`, {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify({ order_id: orderId }),
        });
        const data = await res.json();
        if (!res.ok || !data.paid) throw new Error(data.message || data.error || "Payment not completed yet");
        if (data.license_key) {
          state.licenseKey = data.license_key;
          localStorage.setItem("bolu_license_key", state.licenseKey);
        }
        await refreshWalletBalance();
        if ($("wallet-pending-box")) $("wallet-pending-box").classList.add("hidden");
        setMsg(`Payment confirmed! Wallet balance is now $${state.walletBalanceUsd.toFixed(2)}.`);
      } catch (err) {
        setMsg(`Confirm note: ${err.message}`);
      }
    });
  }

  updateWalletUI();
  if (state.accountEmail) refreshWalletBalance();
}

// --- Boot ---
async function boot() {
  initTabsAndSplitters();
  modelsCtrl = new ModelsCatalogController({
    onUseModel: async (model) => {
      if (model.target_slot === "video_engine" && model.engine_id) {
        await api.updateSettings({ video_engine: model.engine_id });
        await refreshHealthAndSettings();
      } else if (model.target_slot === "voice" && model.voice_profile) {
        $("voice-profile").value = model.voice_profile;
        document.querySelector('[data-tab="voice"]').click();
      } else {
        document.querySelector('[data-tab="settings"]').click();
      }
    },
  });
  await refreshHealthAndSettings();
  await refreshProjects();
  initStage3DUI();
  initSketchUI();
  initPicturesUI();
  initVoiceUI();
  initAccountAndWalletUI();
  await refreshProjectAssets();

  $("project-select").addEventListener("change", async (e) => {
    state.projectId = Number(e.target.value);
    await refreshProjectAssets();
  });

  $("btn-new-project").addEventListener("click", async () => {
    const name = prompt("New project name:", `Bolu Film ${state.projects.length + 1}`);
    if (!name) return;
    const { project } = await api.createProject({ name });
    state.projectId = project.id;
    await refreshProjects();
    await refreshProjectAssets();
  });

  if ($("btn-del-project")) {
    $("btn-del-project").addEventListener("click", async () => {
      const cur = state.projects.find((p) => p.id === state.projectId);
      if (!cur) return;
      if (!confirm(`Delete project "${cur.name}" and all its saved scenes, sketches, voices, and clips?`)) return;
      await api.deleteProject(cur.id);
      state.projectId = null;
      await refreshProjects();
      if (!state.projects.length) {
        const { project } = await api.createProject({ name: "Bolu Film 1" });
        state.projectId = project.id;
        await refreshProjects();
      }
      await refreshProjectAssets();
    });
  }

  if ($("btn-clear-all-jobs")) {
    $("btn-clear-all-jobs").addEventListener("click", async () => {
      if (!state.jobs.length) return;
      if (!confirm(`Delete all ${state.jobs.length} generated video(s) in this project?`)) return;
      for (const j of state.jobs) {
        await api.deleteJob(j.id);
      }
      await refreshProjectAssets();
    });
  }

  $("btn-generate-video").addEventListener("click", () => {
    syncMotionPrompt();
    triggerGenerate();
  });

  $("gen-character").addEventListener("input", () => {
    if (state.promptManuallyEdited) {
      clearTimeout(state._charSyncTimer);
      state._charSyncTimer = setTimeout(() => {
        if (state.promptManuallyEdited) syncSceneFromPrompt();
      }, 650);
    } else {
      syncMotionPrompt(true);
    }
  });

  $("gen-input-kind").addEventListener("change", () => {
    if (state.promptManuallyEdited) {
      setPromptManualMode(true);
    } else {
      syncMotionPrompt(true);
    }
  });

  $("gen-prompt").addEventListener("input", () => {
    setPromptManualMode(true);
    if ($("gen-duration-unit") && $("gen-duration-unit").value === "auto") {
      const autoSec = getEffectiveDurationSec();
      if (stage3d) stage3d.setDuration(autoSec, true);
    }
    updateGenCostBadge();
    // Automatically animate 3D posture from whatever the user writes/pastes
    clearTimeout(state._promptAutoSyncTimer);
    state._promptAutoSyncTimer = setTimeout(() => {
      if ($("gen-prompt").value.trim()) syncSceneFromPrompt();
    }, 550);
  });

  if ($("gen-duration")) $("gen-duration").addEventListener("input", updateGenCostBadge);
  if ($("gen-duration-unit")) $("gen-duration-unit").addEventListener("change", updateGenCostBadge);
  if ($("gen-video-engine")) $("gen-video-engine").addEventListener("change", updateGenCostBadge);
  updateGenCostBadge();

  $("gen-prompt").addEventListener("keydown", (e) => {
    if (e.key === "Enter") {
      e.preventDefault();
      syncSceneFromPrompt();
    }
  });

  $("toggle-auto-transcribe").addEventListener("change", (e) => {
    if (e.target.checked) {
      setPromptManualMode(false);
      syncMotionPrompt(true);
    }
  });

  $("btn-sync-motion").addEventListener("click", () => {
    if ($("gen-prompt").value.trim()) {
      syncSceneFromPrompt();
    } else {
      syncMotionPrompt(true);
    }
  });

  $("gen-duration-unit").addEventListener("change", (e) => {
    const unit = e.target.value;
    const durInput = $("gen-duration");
    if (unit === "auto") {
      durInput.readOnly = true;
      const autoSec = getEffectiveDurationSec();
      if (stage3d) stage3d.setDuration(autoSec, state.promptManuallyEdited);
    } else if (unit === "min") {
      durInput.readOnly = false;
      const curSec = stage3d ? stage3d.durationSec : 60;
      durInput.value = Number(Math.max(0.5, curSec / 60).toFixed(1));
      if (stage3d) stage3d.setDuration(getEffectiveDurationSec(), state.promptManuallyEdited);
    } else {
      durInput.readOnly = false;
      const curSec = stage3d ? stage3d.durationSec : 4;
      durInput.value = Math.round(curSec);
      if (stage3d) stage3d.setDuration(getEffectiveDurationSec(), state.promptManuallyEdited);
    }
  });
  $("gen-duration").readOnly = $("gen-duration-unit").value === "auto";

  $("gen-duration").addEventListener("change", () => {
    if ($("gen-duration-unit").value === "auto") {
      $("gen-duration-unit").value = "sec";
      $("gen-duration").readOnly = false;
    }
    if (stage3d) stage3d.setDuration(getEffectiveDurationSec(), state.promptManuallyEdited);
  });

  $("btn-clear-failed-jobs").addEventListener("click", async () => {
    const failed = state.jobs.filter((j) => j.status === "failed");
    for (const j of failed) {
      await api.deleteJob(j.id);
    }
    await refreshProjectAssets();
  });

  syncMotionPrompt(true);

  $("btn-save-settings").addEventListener("click", async () => {
    await api.updateSettings({
      video_engine: $("set-video-engine").value,
    });
    await refreshHealthAndSettings();
    $("settings-save-msg").textContent = "Saved ✓";
    setTimeout(() => ($("settings-save-msg").textContent = ""), 2500);
  });
}

boot().catch((err) => {
  console.error(err);
  $("health-pill").textContent = `Error: ${err.message}`;
});
