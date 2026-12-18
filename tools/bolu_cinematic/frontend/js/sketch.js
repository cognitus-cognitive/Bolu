/**
 * 2D Storyboard Sketch-to-Video Canvas Controller.
 */

export class SketchController {
  constructor(canvasEl, onUpdate, overlayCanvasEl = null) {
    this.canvas = canvasEl;
    this.ctx = canvasEl.getContext("2d");
    this.overlayCanvas = overlayCanvasEl;
    this.overlayCtx = overlayCanvasEl ? overlayCanvasEl.getContext("2d") : null;
    this.onUpdate = onUpdate || (() => {});

    this.tool = "pen";
    this.color = "#1e2430";
    this.size = 5;
    this.showGrid = true;
    this.onionSkin = true;

    this.frames = [];
    this.frameMetrics = [];
    this.currentIndex = 0;
    this.undoStack = [];
    this.redoStack = [];

    this.isPlaying = false;
    this.fps = 4;
    this._playTimer = null;

    this._drawing = false;
    this._startPt = null;
    this._snapshotBeforeShape = null;

    this._initFirstFrame();
    this._bindEvents();
  }

  _blankFrameDataUrl() {
    const off = document.createElement("canvas");
    off.width = this.canvas.width;
    off.height = this.canvas.height;
    const octx = off.getContext("2d");
    octx.fillStyle = "#f5f2eb";
    octx.fillRect(0, 0, off.width, off.height);
    return off.toDataURL("image/png");
  }

  _initFirstFrame() {
    this.frames = [this._blankFrameDataUrl()];
    this.currentIndex = 0;
    this.drawSampleScene();
  }

  drawSampleScene() {
    const w = this.canvas.width;
    const h = this.canvas.height;
    const c = this.ctx;
    this._pushUndo();
    c.fillStyle = "#f5f2eb";
    c.fillRect(0, 0, w, h);

    // Horizon & perspective lines
    c.strokeStyle = "#8a96a8";
    c.lineWidth = 2;
    c.beginPath();
    c.moveTo(0, h * 0.68);
    c.lineTo(w, h * 0.68);
    c.moveTo(w * 0.5, h * 0.68);
    c.lineTo(w * 0.08, h);
    c.moveTo(w * 0.5, h * 0.68);
    c.lineTo(w * 0.92, h);
    c.stroke();

    // Stylized silhouette character + motion arc
    c.strokeStyle = "#1e2430";
    c.lineWidth = 5;
    c.lineCap = "round";
    // Head
    c.beginPath();
    c.arc(w * 0.44, h * 0.34, 34, 0, Math.PI * 2);
    c.stroke();
    // Torso & coat
    c.beginPath();
    c.moveTo(w * 0.44, h * 0.41);
    c.lineTo(w * 0.42, h * 0.63);
    c.moveTo(w * 0.35, h * 0.47);
    c.lineTo(w * 0.56, h * 0.45);
    c.moveTo(w * 0.42, h * 0.63);
    c.lineTo(w * 0.36, h * 0.84);
    c.moveTo(w * 0.42, h * 0.63);
    c.lineTo(w * 0.51, h * 0.83);
    c.stroke();

    // Camera motion arrow in amber
    c.strokeStyle = "#d49442";
    c.lineWidth = 4;
    c.beginPath();
    c.moveTo(w * 0.62, h * 0.56);
    c.quadraticCurveTo(w * 0.72, h * 0.45, w * 0.8, h * 0.48);
    c.lineTo(w * 0.77, h * 0.44);
    c.moveTo(w * 0.8, h * 0.48);
    c.lineTo(w * 0.76, h * 0.52);
    c.stroke();

    this._commitCurrentFrame();
  }

  _pushUndo() {
    this.undoStack.push(this.canvas.toDataURL("image/png"));
    if (this.undoStack.length > 25) this.undoStack.shift();
    this.redoStack = [];
  }

  undo() {
    if (!this.undoStack.length) return;
    this.redoStack.push(this.canvas.toDataURL("image/png"));
    const prev = this.undoStack.pop();
    this._loadDataUrlIntoCanvas(prev, true);
  }

  redo() {
    if (!this.redoStack.length) return;
    this.undoStack.push(this.canvas.toDataURL("image/png"));
    const next = this.redoStack.pop();
    this._loadDataUrlIntoCanvas(next, true);
  }

  clearCurrent() {
    this._pushUndo();
    this.ctx.fillStyle = "#f5f2eb";
    this.ctx.fillRect(0, 0, this.canvas.width, this.canvas.height);
    this._commitCurrentFrame();
  }

  addFrame() {
    this.stopPlay();
    this._commitCurrentFrame();
    this.frames.splice(this.currentIndex + 1, 0, this._blankFrameDataUrl());
    this.frameMetrics.splice(this.currentIndex + 1, 0, null);
    this.selectFrame(this.currentIndex + 1);
  }

  duplicateFrame() {
    this.stopPlay();
    this._commitCurrentFrame();
    const copy = this.frames[this.currentIndex];
    const metricsCopy = this.frameMetrics[this.currentIndex]
      ? { ...this.frameMetrics[this.currentIndex] }
      : null;
    this.frames.splice(this.currentIndex + 1, 0, copy);
    this.frameMetrics.splice(this.currentIndex + 1, 0, metricsCopy);
    this.selectFrame(this.currentIndex + 1);
  }

  deleteFrame() {
    if (this.frames.length <= 1) return;
    this.stopPlay();
    this.frames.splice(this.currentIndex, 1);
    this.frameMetrics.splice(this.currentIndex, 1);
    this.currentIndex = Math.max(0, Math.min(this.frames.length - 1, this.currentIndex));
    this.selectFrame(this.currentIndex);
  }

  selectFrame(idx, skipTranscribe = false) {
    this.currentIndex = Math.max(0, Math.min(this.frames.length - 1, idx));
    this.undoStack = [];
    this.redoStack = [];
    this._loadDataUrlIntoCanvas(this.frames[this.currentIndex], false, skipTranscribe);
  }

  setShowGrid(visible) {
    this.showGrid = Boolean(visible);
    this._renderOverlay();
  }

  setOnionSkin(visible) {
    this.onionSkin = Boolean(visible);
    this._renderOverlay();
  }

  setFps(fps) {
    this.fps = Math.max(1, Math.min(24, Number(fps) || 4));
    if (this.isPlaying) {
      this._startPlayInterval();
    }
  }

  togglePlay() {
    if (this.isPlaying) {
      this.stopPlay();
      return false;
    }
    this._commitCurrentFrame();
    if (this.frames.length < 2) {
      this.isPlaying = false;
      this.onUpdate({
        type: "play_hint",
        message: "Click '+ Frame' or 'Duplicate' and draw the next pose to animate your sketch",
      });
      this.onUpdate({ type: "play_changed", isPlaying: false });
      return false;
    }
    this.isPlaying = true;
    this._renderOverlay();
    this.onUpdate({ type: "play_changed", isPlaying: true });
    this._startPlayInterval();
    return true;
  }

  _startPlayInterval() {
    if (this._playTimer) clearInterval(this._playTimer);
    const delayMs = Math.max(60, Math.round(1000 / this.fps));
    this._playTimer = setInterval(() => {
      if (!this.isPlaying || this.frames.length < 2) return;
      const nextIdx = (this.currentIndex + 1) % this.frames.length;
      if (nextIdx === 0) {
        this.onUpdate({ type: "play_cycle_end" });
      }
      this.selectFrame(nextIdx, true);
    }, delayMs);
  }

  stopPlay() {
    const wasPlaying = this.isPlaying;
    if (this._playTimer) {
      clearInterval(this._playTimer);
      this._playTimer = null;
    }
    this.isPlaying = false;
    this._renderOverlay();
    if (wasPlaying) {
      this.onUpdate({ type: "play_changed", isPlaying: false });
    }
  }

  loadSavedSketch(sketchRow) {
    this.stopPlay();
    try {
      const frames = JSON.parse(sketchRow.frames_json || "[]");
      if (Array.isArray(frames) && frames.length > 0) {
        this.frames = frames;
        this.frameMetrics = frames.map(() => null);
        this.selectFrame(0);
      }
    } catch (e) {
      console.error("Failed loading sketch", e);
    }
  }

  importImageFile(file) {
    const reader = new FileReader();
    reader.onload = () => {
      const img = new Image();
      img.onload = () => {
        this._pushUndo();
        this.ctx.fillStyle = "#f5f2eb";
        this.ctx.fillRect(0, 0, this.canvas.width, this.canvas.height);
        const scale = Math.min(this.canvas.width / img.width, this.canvas.height / img.height);
        const dw = img.width * scale;
        const dh = img.height * scale;
        this.ctx.drawImage(
          img,
          (this.canvas.width - dw) / 2,
          (this.canvas.height - dh) / 2,
          dw,
          dh
        );
        this._commitCurrentFrame();
      };
      img.src = reader.result;
    };
    reader.readAsDataURL(file);
  }

  _loadDataUrlIntoCanvas(dataUrl, commit, skipTranscribe = false) {
    const targetIdx = this.currentIndex;
    const img = new Image();
    img.onload = () => {
      this.ctx.clearRect(0, 0, this.canvas.width, this.canvas.height);
      this.ctx.drawImage(img, 0, 0, this.canvas.width, this.canvas.height);
      this.frameMetrics[targetIdx] = this._computeCanvasMetrics();
      this._renderOverlay();
      if (commit) this._commitCurrentFrame();
      else this.onUpdate({ type: "frames_changed", skipTranscribe: Boolean(skipTranscribe) });
    };
    img.src = dataUrl;
  }

  _commitCurrentFrame() {
    this.frames[this.currentIndex] = this.canvas.toDataURL("image/png");
    this.frameMetrics[this.currentIndex] = this._computeCanvasMetrics();
    this._renderOverlay();
    this.onUpdate({ type: "frames_changed" });
  }

  _renderOverlay() {
    if (!this.overlayCanvas || !this.overlayCtx) return;
    const w = this.overlayCanvas.width;
    const h = this.overlayCanvas.height;
    const octx = this.overlayCtx;
    octx.clearRect(0, 0, w, h);

    const drawGrid = () => {
      if (!this.showGrid || this.isPlaying) return;
      octx.save();
      octx.strokeStyle = "rgba(45, 78, 128, 0.16)";
      octx.lineWidth = 1;
      octx.setLineDash([6, 6]);
      [w / 3, (w * 2) / 3, w / 2].forEach((x) => {
        octx.beginPath();
        octx.moveTo(x, 0);
        octx.lineTo(x, h);
        octx.stroke();
      });
      [h / 3, (h * 2) / 3, h / 2].forEach((y) => {
        octx.beginPath();
        octx.moveTo(0, y);
        octx.lineTo(w, y);
        octx.stroke();
      });
      octx.restore();
    };

    if (this.onionSkin && this.currentIndex > 0 && !this.isPlaying) {
      const idxSnapshot = this.currentIndex;
      const prevSrc = this.frames[idxSnapshot - 1];
      const img = new Image();
      img.onload = () => {
        if (this.currentIndex !== idxSnapshot || !this.onionSkin || this.isPlaying) return;
        octx.clearRect(0, 0, w, h);
        octx.save();
        octx.globalAlpha = 0.24;
        octx.drawImage(img, 0, 0, w, h);
        octx.restore();
        drawGrid();
      };
      img.src = prevSrc;
    } else {
      drawGrid();
    }
  }

  _computeCanvasMetrics() {
    const w = this.canvas.width;
    const h = this.canvas.height;
    const data = this.ctx.getImageData(0, 0, w, h).data;
    let count = 0;
    let sumX = 0;
    let sumY = 0;
    let minX = w;
    let minY = h;
    let maxX = 0;
    let maxY = 0;
    const step = 4;
    for (let y = 0; y < h; y += step) {
      const rowOff = y * w * 4;
      for (let x = 0; x < w; x += step) {
        const i = rowOff + x * 4;
        const r = data[i];
        const g = data[i + 1];
        const b = data[i + 2];
        // Non-paper stroke pixel (#f5f2eb)
        if (r < 226 || g < 222 || b < 214) {
          count++;
          sumX += x;
          sumY += y;
          if (x < minX) minX = x;
          if (x > maxX) maxX = x;
          if (y < minY) minY = y;
          if (y > maxY) maxY = y;
        }
      }
    }
    if (count === 0) {
      return { cx: 0.5, cy: 0.5, bw: 0, bh: 0, area: 0 };
    }
    return {
      cx: sumX / count / w,
      cy: sumY / count / h,
      bw: Math.max(0.01, (maxX - minX) / w),
      bh: Math.max(0.01, (maxY - minY) / h),
      area: count,
    };
  }

  transcribeMotion(characterDesc = "") {
    const subject = (characterDesc || "").trim() || "Photorealistic cinematic subject following the storyboard";
    this.frameMetrics[this.currentIndex] = this._computeCanvasMetrics();

    if (this.frames.length <= 1) {
      const m0 = this.frameMetrics[0] || { cx: 0.5, cy: 0.5 };
      const posHint =
        m0.cx < 0.38 ? "framed on the left" : m0.cx > 0.62 ? "framed on the right" : "centered in frame";
      return `${subject} ${posHint}, faithfully adapted from the storyboard composition with smooth cinematic motion and atmospheric lighting`;
    }

    const transitions = [];
    for (let i = 0; i < this.frames.length - 1; i++) {
      const a = this.frameMetrics[i];
      const b = this.frameMetrics[i + 1];
      const cues = [];
      if (a && b && a.area > 0 && b.area > 0) {
        const dx = b.cx - a.cx;
        const dy = b.cy - a.cy;
        const areaRatio = (b.bw * b.bh) / Math.max(0.0005, a.bw * a.bh);
        if (Math.abs(dx) > 0.035) cues.push(dx > 0 ? "moves to the right" : "moves to the left");
        if (Math.abs(dy) > 0.035) cues.push(dy < 0 ? "rises or leaps upward" : "drops downward");
        if (areaRatio > 1.25) cues.push("advances closer toward the camera");
        else if (areaRatio < 0.78) cues.push("moves further into the background");
      }
      transitions.push(`F${i + 1}→F${i + 2}: ${cues.length ? cues.join(", ") : "animates smoothly into the next drawn pose"}`);
    }

    return `${subject} animated across ${this.frames.length} storyboard frames (${transitions.join("; ")}), rendered with realistic 24fps motion and cinema lighting`;
  }

  _drawEntity(c, kind, cx, cy, armLift, stride, color, scale = 1.0) {
    c.save();
    c.translate(cx, cy);
    c.scale(scale, scale);
    c.strokeStyle = color;
    c.fillStyle = color;
    c.lineWidth = Math.max(2.5, 6 / Math.sqrt(scale));
    c.lineCap = "round";
    c.lineJoin = "round";

    if (kind === "quadruped") {
      // Horizontal animal body, head, ears, tail, 4 legs
      c.beginPath();
      c.ellipse(0, 10, 62, 28, 0, 0, Math.PI * 2);
      c.stroke();
      c.beginPath();
      c.arc(72, -16, 22, 0, Math.PI * 2);
      c.stroke();
      // Ears & tail
      c.beginPath();
      c.moveTo(64, -36);
      c.lineTo(58, -56);
      c.lineTo(74, -38);
      c.moveTo(-60, 4);
      c.quadraticCurveTo(-92, -20, -86, -42);
      // 4 legs
      c.moveTo(42, 30);
      c.lineTo(48 + stride * 0.45, 96);
      c.moveTo(22, 34);
      c.lineTo(18 - stride * 0.45, 96);
      c.moveTo(-34, 32);
      c.lineTo(-42 - stride * 0.45, 96);
      c.moveTo(-50, 28);
      c.lineTo(-56 + stride * 0.45, 96);
      c.stroke();
    } else if (kind === "winged") {
      // Bird / dragon body + flapping wings
      const flap = armLift * 0.85;
      c.beginPath();
      c.ellipse(0, 0, 34, 18, 0, 0, Math.PI * 2);
      c.stroke();
      c.beginPath();
      c.arc(42, -12, 14, 0, Math.PI * 2);
      c.stroke();
      c.beginPath();
      // Beak & tail
      c.moveTo(56, -12);
      c.lineTo(76, -8);
      c.lineTo(54, -4);
      c.moveTo(-34, 2);
      c.lineTo(-76, -12);
      // Left & right wings
      c.moveTo(-8, -8);
      c.quadraticCurveTo(-56, flap - 20, -108, flap);
      c.moveTo(8, -8);
      c.quadraticCurveTo(56, flap - 20, 108, flap);
      c.stroke();
    } else if (kind === "robot") {
      // Boxy armored robot
      c.strokeRect(-22, -118, 44, 38); // head
      c.strokeRect(-36, -74, 72, 92); // torso
      c.beginPath();
      c.moveTo(-36, -60);
      c.lineTo(-78, armLift);
      c.moveTo(36, -60);
      c.lineTo(78, armLift);
      c.moveTo(-18, 18);
      c.lineTo(-26 - stride * 0.4, 114);
      c.moveTo(18, 18);
      c.lineTo(26 + stride * 0.4, 114);
      c.stroke();
    } else if (kind === "vehicle") {
      // Sleek car / spaceship chassis + canopy + wheels
      c.beginPath();
      c.rect(-78, -6, 156, 44);
      c.moveTo(-46, -6);
      c.lineTo(-26, -42);
      c.lineTo(34, -42);
      c.lineTo(54, -6);
      c.stroke();
      c.beginPath();
      c.arc(-44, 44, 22, 0, Math.PI * 2);
      c.stroke();
      c.beginPath();
      c.arc(44, 44, 22, 0, Math.PI * 2);
      c.stroke();
    } else {
      // Human figure
      c.beginPath();
      c.arc(0, -95, 28, 0, Math.PI * 2);
      c.stroke();
      c.beginPath();
      c.moveTo(0, -66);
      c.lineTo(0, 32);
      c.moveTo(0, -52);
      c.lineTo(-54, armLift);
      c.moveTo(0, -52);
      c.lineTo(54, armLift);
      c.moveTo(0, 32);
      c.lineTo(-26 - stride * 0.4, 120);
      c.moveTo(0, 32);
      c.lineTo(26 + stride * 0.4, 120);
      c.stroke();
    }
    c.restore();
  }

  _detectEntitySpec(text) {
    const t = String(text || "").toLowerCase();
    const kindClean = t.replace(/\b(machine\s+learning|chat\s*bot|ai\s+bot|bot\s+replies?|robotic\s+[a-z]+|computer\s+school)\b/g, " ");
    let kind = "human";
    if (/\b(bird|birds|eagle|hawk|crow|owl|dragon|dragons|phoenix|bat|butterfly|angel|winged|flock)\b/.test(kindClean)) kind = "winged";
    else if (/\b(car|cars|truck|tank|ship|spaceship|spaceships|jet|plane|drone|boat|vehicle|vehicles|fleet|rocket)\b/.test(kindClean)) kind = "vehicle";
    else if (/\b(robot|robots|mech|mechs|cyborg|android|droid|mecha)\b/.test(kindClean)) kind = "robot";
    else if (/\b(dog|dogs|wolf|wolves|cat|cats|lion|tiger|bear|horse|horses|animal|animals|creature|creatures|monster|dinosaur|herd|pack)\b/.test(kindClean)) kind = "quadruped";

    const cleaned = t
      .replace(/\(\s*\d{1,3}\s*(?:yo|yrs?|years?\s*old)?\s*\)/g, " ")
      .replace(/\b(?:scene|act|shot|part|chapter|episode|ep|page|age|aged|cohort|floor|room|line|year|level|stage|step|version|take)\s*#?\s*\d+\b/g, " ")
      .replace(/\b\d+\s*(?:-|\s)?(?:year|yr)s?[\s-]*old\b/g, " ")
      .replace(/\b\d+[a-z]+\b/g, " ")
      .replace(/\b[a-z]+\d+\b/g, " ")
      .replace(/\b\d+(?:\.\d+)?\s*(?:s|sec|secs|seconds|ms|fps|hz|khz|px|p|k|d|naira|dollars?|usd|ngn|gbp|eur|%|am|pm)\b/g, " ")
      .replace(/\b\d+:\d+\b/g, " ");
    let count = 1;
    const dm = cleaned.match(/\b(\d{1,3})\b/);
    if (dm) {
      const n = parseInt(dm[1], 10);
      if (n >= 2 && n <= 200) count = n;
    } else if (/\b(a\s+hundred|one\s+hundred|hundreds?|hundred)\b/.test(cleaned)) {
      count = 100;
    } else if (/\b(fifty)\b/.test(cleaned)) count = 50;
    else if (/\b(twenty)\b/.test(cleaned)) count = 20;
    else if (/\b(dozen|twelve)\b/.test(cleaned)) count = 12;
    else if (/\b(ten)\b/.test(cleaned)) count = 10;
    else if (/\b(eight)\b/.test(cleaned)) count = 8;
    else if (/\b(six)\b/.test(cleaned)) count = 6;
    else if (/\b(five)\b/.test(cleaned)) count = 5;
    else if (/\b(four)\b/.test(cleaned)) count = 4;
    else if (/\b(three|trio)\b/.test(cleaned)) count = 3;
    else if (/\b(two|couple|duo|pair|both|each\s+other|fight|fighting|shake\s+hands|duel)\b/.test(cleaned)) count = 2;
    else if (/\b(army|legion|horde|swarm)\b/.test(cleaned)) count = 40;
    else if (/\b(crowd|flock|herd|fleet|pack)\b/.test(cleaned)) count = 16;
    else if (/\b(group|squad|team)\b/.test(cleaned)) count = 5;

    return { kind, count };
  }

  syncFromPrompt(promptText, characterText = "") {
    this.stopPlay();
    const text = `${characterText} ${promptText}`.toLowerCase();
    const w = this.canvas.width;
    const h = this.canvas.height;
    const palette = ["#1e2430", "#b84333", "#2c6eb5", "#2f9e66", "#d49442", "#6b46c1", "#1d7a8c", "#8c3b5e"];
    const { kind, count } = this._detectEntitySpec(text);
    const drawCount = Math.min(100, count);

    const startsLeft = text.includes("from the left") || text.includes("on the left");
    const goesRight = text.includes("to the right") || text.includes("right");
    const goesLeft = text.includes("to the left") || (!startsLeft && text.includes("left"));
    const jumps = /\b(jump|leap|hop|fly|flying|soar|rise|flip|backflip)\b/.test(text);
    const crouches = /\b(crouch|kneel|duck|low|sit)\b/.test(text);
    const armsUp = /\b(both arms|arms up|raise|wave|cheer|victory|fight|punch|shake|dance|fly|flying)\b/.test(text);

    const startX = startsLeft ? 0.25 : goesLeft ? 0.68 : 0.45;
    const endX = goesRight ? 0.75 : goesLeft ? 0.26 : startX + 0.12;
    const xs = [startX, (startX + endX) * 0.5, endX];
    const ys = jumps || kind === "winged" ? [0.5, 0.34, 0.48] : crouches ? [0.56, 0.64, 0.66] : [0.55, 0.53, 0.55];
    const approaching = /\b(meet|shake|fight|hug|face|each other)\b/.test(text);

    const generated = [];
    for (let i = 0; i < 3; i++) {
      const off = document.createElement("canvas");
      off.width = w;
      off.height = h;
      const c = off.getContext("2d");
      c.fillStyle = "#f5f2eb";
      c.fillRect(0, 0, w, h);

      // Ground horizon
      c.strokeStyle = "#8a96a8";
      c.lineWidth = 2;
      c.beginPath();
      c.moveTo(0, h * 0.76);
      c.lineTo(w, h * 0.76);
      c.stroke();

      const armLift = armsUp ? (i % 2 === 0 ? -40 : -112) : -10 - i * 18;
      const stride = (i % 2 === 0 ? 1 : -1) * 32;

      if (drawCount > 8) {
        const cols = Math.ceil(Math.sqrt(drawCount * 1.6));
        const rows = Math.ceil(drawCount / cols);
        const figScale = Math.max(0.22, Math.min(0.55, 2.2 / cols));
        for (let p = 0; p < drawCount; p++) {
          const row = Math.floor(p / cols);
          const col = p % cols;
          const depthFrac = rows > 1 ? row / (rows - 1) : 0.5;
          const px = 0.08 + (col + 0.5) / cols * 0.84 + (i - 1) * 0.025;
          const py = (kind === "winged" ? 0.2 : 0.36) + depthFrac * 0.36 + (i % 2 === 0 ? 0 : -0.015);
          const sc = figScale * (0.65 + depthFrac * 0.55);
          this._drawEntity(c, kind, w * Math.max(0.05, Math.min(0.95, px)), h * py, armLift, p % 2 === 0 ? stride : -stride, palette[p % palette.length], sc);
        }
      } else {
        const figScale = drawCount <= 2 ? 1.0 : Math.max(0.58, 1.15 - drawCount * 0.08);
        for (let p = 0; p < drawCount; p++) {
          const frac = drawCount === 1 ? 0 : (p - (drawCount - 1) / 2) / Math.max(1, drawCount - 1);
          let px = xs[i] + frac * Math.min(0.66, drawCount * 0.16);
          if (drawCount === 2 && approaching) {
            px = p === 0 ? 0.28 + i * 0.06 : 0.72 - i * 0.06;
          }
          const py = ys[i] + (p % 2 === 0 ? 0 : -0.02);
          const col = palette[p % palette.length];
          const aLift = p % 2 === 0 ? armLift : armsUp ? -105 + i * 14 : armLift;
          const pStride = p % 2 === 0 ? stride : -stride;
          this._drawEntity(c, kind, w * Math.max(0.1, Math.min(0.9, px)), h * py, aLift, pStride, col, figScale);
        }
      }

      generated.push(off.toDataURL("image/png"));
    }

    this.frames = generated;
    this.frameMetrics = generated.map(() => null);
    this.currentIndex = 0;
    this._loadDataUrlIntoCanvas(this.frames[0], false, true);
    this.onUpdate({ type: "frames_changed", skipTranscribe: true });
    this.togglePlay();
    return this.frames.length;
  }

  async exportFrames() {
    this.frames[this.currentIndex] = this.canvas.toDataURL("image/png");
    const out = [];
    for (const src of this.frames) {
      if (typeof src === "string" && src.startsWith("data:")) {
        out.push(src);
      } else if (typeof src === "string" && src.trim()) {
        // Convert saved /media/... URL back to PNG data URL before sending to backend
        const dataUrl = await new Promise((resolve) => {
          const img = new Image();
          img.onload = () => {
            const off = document.createElement("canvas");
            off.width = this.canvas.width;
            off.height = this.canvas.height;
            off.getContext("2d").drawImage(img, 0, 0, off.width, off.height);
            resolve(off.toDataURL("image/png"));
          };
          img.onerror = () => resolve(this._blankFrameDataUrl());
          img.src = src;
        });
        out.push(dataUrl);
      }
    }
    return out;
  }

  _canvasPoint(e) {
    const rect = this.canvas.getBoundingClientRect();
    return {
      x: ((e.clientX - rect.left) / rect.width) * this.canvas.width,
      y: ((e.clientY - rect.top) / rect.height) * this.canvas.height,
    };
  }

  _bindEvents() {
    const c = this.canvas;
    c.addEventListener("pointerdown", (e) => {
      if (this.isPlaying) this.stopPlay();
      c.setPointerCapture(e.pointerId);
      this._pushUndo();
      this._drawing = true;
      const pt = this._canvasPoint(e);
      this._startPt = pt;

      if (["line", "rect", "circle"].includes(this.tool)) {
        this._snapshotBeforeShape = this.ctx.getImageData(0, 0, c.width, c.height);
      } else {
        this.ctx.beginPath();
        this.ctx.moveTo(pt.x, pt.y);
        this._strokeDot(pt);
      }
    });

    c.addEventListener("pointermove", (e) => {
      if (!this._drawing) return;
      const pt = this._canvasPoint(e);
      if (["line", "rect", "circle"].includes(this.tool)) {
        this.ctx.putImageData(this._snapshotBeforeShape, 0, 0);
        this._drawShape(this._startPt, pt);
      } else {
        this.ctx.strokeStyle = this.tool === "eraser" ? "#f5f2eb" : this.color;
        this.ctx.lineWidth = this.tool === "brush" ? this.size * 2.2 : this.size;
        this.ctx.lineCap = "round";
        this.ctx.lineJoin = "round";
        this.ctx.globalAlpha = this.tool === "brush" ? 0.55 : 1.0;
        this.ctx.lineTo(pt.x, pt.y);
        this.ctx.stroke();
        this.ctx.globalAlpha = 1.0;
      }
    });

    const finish = () => {
      if (!this._drawing) return;
      this._drawing = false;
      this._snapshotBeforeShape = null;
      this._commitCurrentFrame();
    };
    c.addEventListener("pointerup", finish);
    c.addEventListener("pointercancel", finish);
  }

  _strokeDot(pt) {
    this.ctx.fillStyle = this.tool === "eraser" ? "#f5f2eb" : this.color;
    const r = (this.tool === "brush" ? this.size * 1.1 : this.size * 0.5);
    this.ctx.beginPath();
    this.ctx.arc(pt.x, pt.y, Math.max(1, r), 0, Math.PI * 2);
    this.ctx.fill();
  }

  _drawShape(a, b) {
    const ctx = this.ctx;
    ctx.strokeStyle = this.color;
    ctx.lineWidth = this.size;
    ctx.lineCap = "round";
    ctx.beginPath();
    if (this.tool === "line") {
      ctx.moveTo(a.x, a.y);
      ctx.lineTo(b.x, b.y);
    } else if (this.tool === "rect") {
      ctx.rect(a.x, a.y, b.x - a.x, b.y - a.y);
    } else if (this.tool === "circle") {
      const rx = Math.abs(b.x - a.x) / 2;
      const ry = Math.abs(b.y - a.y) / 2;
      ctx.ellipse((a.x + b.x) / 2, (a.y + b.y) / 2, Math.max(1, rx), Math.max(1, ry), 0, 0, Math.PI * 2);
    }
    ctx.stroke();
  }
}
