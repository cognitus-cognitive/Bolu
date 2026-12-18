import * as THREE from "/vendor/three.module.min.js";

const DEG = Math.PI / 180;
const RAD = 180 / Math.PI;

const ACTOR_COLORS = [
  "#3d6fa8",
  "#c25b3f",
  "#2f9e66",
  "#d49442",
  "#7b52ab",
  "#2c8899",
  "#b8436d",
  "#5a7d3a",
];

const JOINT_ORDER = [
  "pelvis",
  "spine",
  "chest",
  "neck",
  "head",
  "lShoulder",
  "lElbow",
  "lWrist",
  "rShoulder",
  "rElbow",
  "rWrist",
  "lHip",
  "lKnee",
  "lAnkle",
  "rHip",
  "rKnee",
  "rAnkle",
];

const JOINT_LABELS = {
  pelvis: "Pelvis (Root Hip)",
  spine: "Spine",
  chest: "Chest",
  neck: "Neck",
  head: "Head",
  lShoulder: "Left Shoulder",
  lElbow: "Left Elbow",
  lWrist: "Left Wrist",
  rShoulder: "Right Shoulder",
  rElbow: "Right Elbow",
  rWrist: "Right Wrist",
  lHip: "Left Hip",
  lKnee: "Left Knee",
  lAnkle: "Left Ankle",
  rHip: "Right Hip",
  rKnee: "Right Knee",
  rAnkle: "Right Ankle",
};

const POSE_ALIASES = {
  jump: "cheer",
  run: "sprint",
  walk: "stride",
  spin: "dance",
  flip: "backflip",
};

const POSE_PRESETS = {
  // Note on Three.js shoulder Z axis:
  // Left arm extends along -X -> +Z rotates DOWN toward body, -Z raises UP overhead.
  // Right arm extends along +X -> -Z rotates DOWN toward body, +Z raises UP overhead.
  tpose: {
    pelvis: [0, 0, 0], spine: [0, 0, 0], chest: [0, 0, 0], neck: [0, 0, 0], head: [0, 0, 0],
    lShoulder: [0, 0, 0], lElbow: [0, 0, 0], lWrist: [0, 0, 0],
    rShoulder: [0, 0, 0], rElbow: [0, 0, 0], rWrist: [0, 0, 0],
    lHip: [0, 0, 0], lKnee: [0, 0, 0], lAnkle: [0, 0, 0],
    rHip: [0, 0, 0], rKnee: [0, 0, 0], rAnkle: [0, 0, 0],
  },
  idle: {
    pelvis: [0, 6, 0], spine: [3, -3, 0], chest: [2, -4, 0], head: [-3, 8, 1],
    lShoulder: [6, 0, 74], lElbow: [-16, 0, 8],
    rShoulder: [-4, 0, -72], rElbow: [-14, 0, -8],
    lHip: [-4, 4, -3], lKnee: [8, 0, 0],
    rHip: [4, -4, 3], rKnee: [5, 0, 0],
  },
  talk: {
    pelvis: [0, 8, 0], spine: [4, -6, 0], chest: [2, -4, 0], head: [-4, 12, 5],
    lShoulder: [-22, 18, 52], lElbow: [-68, 0, 14],
    rShoulder: [-32, -22, -46], rElbow: [-78, 0, -18],
    lHip: [-4, 5, -4], lKnee: [8, 0, 0],
    rHip: [4, -5, 4], rKnee: [6, 0, 0],
  },
  work: {
    pelvis: [8, 0, 0], spine: [14, 0, 0], chest: [10, 0, 0], head: [18, 4, 0],
    lShoulder: [-46, 26, 44], lElbow: [-74, 0, 18],
    rShoulder: [-52, -26, -42], rElbow: [-82, 0, -18],
    lHip: [-10, 4, -4], lKnee: [14, 0, 0],
    rHip: [6, -4, 4], rKnee: [10, 0, 0],
  },
  type: {
    pelvis: [-6, 0, 0], spine: [10, 0, 0], chest: [10, 0, 0], head: [18, 0, 0],
    lShoulder: [-38, 22, 56], lElbow: [-84, 0, 12],
    rShoulder: [-42, -22, -56], rElbow: [-86, 0, -12],
    lHip: [-86, 6, -6], lKnee: [86, 0, 0],
    rHip: [-86, -6, 6], rKnee: [86, 0, 0],
  },
  phone: {
    pelvis: [0, -6, 0], spine: [6, 4, 0], chest: [4, 4, 0], head: [22, -8, 4],
    lShoulder: [6, 0, 72], lElbow: [-18, 0, 10],
    rShoulder: [-48, -28, -46], rElbow: [-96, 0, -14], rWrist: [-10, 0, 0],
    lHip: [-4, 4, -3], lKnee: [6, 0, 0],
    rHip: [4, -4, 3], rKnee: [6, 0, 0],
  },
  carry: {
    pelvis: [4, 0, 0], spine: [6, 0, 0], chest: [4, 0, 0], head: [-4, 0, 0],
    lShoulder: [-24, 14, 62], lElbow: [-88, 0, 8],
    rShoulder: [-24, -14, -62], rElbow: [-88, 0, -8],
    lHip: [20, 0, -4], lKnee: [14, 0, 0],
    rHip: [-20, 0, 4], rKnee: [28, 0, 0],
  },
  stride: {
    pelvis: [8, 12, 0], spine: [12, -10, 0], chest: [6, -12, 0], head: [-10, 10, 0],
    lShoulder: [-34, 10, 62], lElbow: [-45, 0, 0],
    rShoulder: [32, -10, -62], rElbow: [-52, 0, 0],
    lHip: [34, 0, -4], lKnee: [18, 0, 0], lAnkle: [-14, 0, 0],
    rHip: [-34, 0, 4], rKnee: [46, 0, 0], rAnkle: [-20, 0, 0],
  },
  sprint: {
    pelvis: [18, 16, 0], spine: [20, -12, 0], chest: [12, -14, 0], head: [-20, 8, 0],
    lShoulder: [-52, 18, 54], lElbow: [-88, 0, 0],
    rShoulder: [46, -16, -54], rElbow: [-92, 0, 0],
    lHip: [46, 0, -4], lKnee: [26, 0, 0], lAnkle: [-18, 0, 0],
    rHip: [-54, 0, 4], rKnee: [68, 0, 0], rAnkle: [-24, 0, 0],
  },
  wave: {
    pelvis: [0, -10, 0], spine: [0, 6, -4], chest: [-4, 8, -4], head: [-6, 10, 6],
    lShoulder: [8, 0, 72], lElbow: [-16, 0, 8],
    rShoulder: [-18, 16, 48], rElbow: [-78, 0, -18], rWrist: [0, 0, -18],
    lHip: [0, 0, -5], rHip: [0, 0, 5],
  },
  cheer: {
    pelvis: [-4, 0, 0], spine: [-8, 0, 0], chest: [-8, 0, 0], head: [-18, 0, 0],
    lShoulder: [-12, 12, -54], lElbow: [-24, 0, -20],
    rShoulder: [-12, -12, 54], rElbow: [-24, 0, 20],
    lHip: [0, 6, -8], lKnee: [10, 0, 0],
    rHip: [0, -6, 8], rKnee: [10, 0, 0],
  },
  crouch: {
    pelvis: [18, 14, 0], spine: [18, -8, 0], chest: [14, -8, 0], head: [-30, 12, 0],
    lShoulder: [18, 18, 52], lElbow: [-68, 0, 0],
    rShoulder: [-12, -16, -54], rElbow: [-78, 0, 0],
    lHip: [-48, 8, -8], lKnee: [76, 0, 0], lAnkle: [-26, 0, 0],
    rHip: [-32, -8, 8], rKnee: [62, 0, 0], rAnkle: [-20, 0, 0],
  },
  kneel: {
    pelvis: [8, 10, 0], spine: [8, -6, 0], chest: [6, -6, 0], head: [-14, 6, 0],
    lShoulder: [10, 10, 64], lElbow: [-32, 0, 10],
    rShoulder: [-10, -10, -64], rElbow: [-42, 0, -10],
    lHip: [-84, 0, -6], lKnee: [88, 0, 0], lAnkle: [0, 0, 0],
    rHip: [18, 0, 6], rKnee: [84, 0, 0], rAnkle: [30, 0, 0],
  },
  sit: {
    pelvis: [-8, 0, 0], spine: [-4, 0, 0], chest: [4, 0, 0], head: [4, 8, 0],
    lShoulder: [14, 16, 66], lElbow: [-46, 0, 12],
    rShoulder: [14, -16, -66], rElbow: [-46, 0, -12],
    lHip: [-88, 8, -8], lKnee: [86, 0, 0], lAnkle: [0, 0, 0],
    rHip: [-88, -8, 8], rKnee: [86, 0, 0], rAnkle: [0, 0, 0],
  },
  kick: {
    pelvis: [-10, -24, -8], spine: [10, 18, 6], chest: [8, 18, 8], head: [-14, -18, 0],
    lShoulder: [-18, 22, 46], lElbow: [-70, 0, 0],
    rShoulder: [16, -24, -48], rElbow: [-72, 0, 0],
    lHip: [14, 0, -6], lKnee: [12, 0, 0],
    rHip: [-86, -8, 10], rKnee: [8, 0, 0], rAnkle: [16, 0, 0],
  },
  punch: {
    pelvis: [8, -28, 0], spine: [12, -18, 0], chest: [12, -26, 0], head: [-16, 46, 0],
    lShoulder: [-34, 40, 42], lElbow: [-105, 0, 0],
    rShoulder: [-88, -12, 8], rElbow: [-8, 0, 0],
    lHip: [-28, 12, -10], lKnee: [34, 0, 0],
    rHip: [24, -14, 10], rKnee: [22, 0, 0],
  },
  guard: {
    pelvis: [12, -22, 0], spine: [12, 10, 0], chest: [10, 14, 0], head: [-18, 18, 0],
    lShoulder: [-46, 36, 38], lElbow: [-110, 0, -18],
    rShoulder: [-52, -32, -38], rElbow: [-112, 0, 18],
    lHip: [-26, 12, -10], lKnee: [38, 0, 0],
    rHip: [20, -12, 10], rKnee: [30, 0, 0],
  },
  fly: {
    pelvis: [58, 0, 0], spine: [-14, 0, 0], chest: [-16, 0, 0], head: [-42, 0, 0],
    lShoulder: [-72, 10, -38], lElbow: [-14, 0, 0],
    rShoulder: [-12, 0, -72], rElbow: [-18, 0, 0],
    lHip: [12, 0, -4], lKnee: [14, 0, 0], lAnkle: [28, 0, 0],
    rHip: [26, 0, 4], rKnee: [44, 0, 0], rAnkle: [28, 0, 0],
  },
  backflip: {
    pelvis: [-12, 0, 0], spine: [-22, 0, 0], chest: [-20, 0, 0], head: [-24, 0, 0],
    lShoulder: [-12, 0, -44], lElbow: [-42, 0, 0],
    rShoulder: [-12, 0, 44], rElbow: [-42, 0, 0],
    lHip: [-72, 0, -6], lKnee: [110, 0, 0],
    rHip: [-72, 0, 6], rKnee: [110, 0, 0],
  },
  dance: {
    pelvis: [0, 22, -6], spine: [-4, -14, 8], chest: [-8, -16, 8], head: [-8, 12, -10],
    lShoulder: [-24, 24, -28], lElbow: [-66, 0, 16],
    rShoulder: [18, -20, -46], rElbow: [-52, 0, -22],
    lHip: [-18, 14, -10], lKnee: [28, 0, 0],
    rHip: [12, -14, 12], rKnee: [16, 0, 0],
  },
  bow: {
    pelvis: [12, 0, 0], spine: [34, 0, 0], chest: [24, 0, 0], head: [18, 0, 0],
    lShoulder: [16, 0, 72], lElbow: [-14, 0, 0],
    rShoulder: [-68, -24, -24], rElbow: [-105, 0, 28],
    lHip: [-12, 0, -4], rHip: [-12, 0, 4],
  },
  hips: {
    pelvis: [0, -8, 4], spine: [-4, 8, -4], chest: [-4, 8, -4], head: [-4, 12, 4],
    lShoulder: [8, 0, 34], lElbow: [-18, 0, 88],
    rShoulder: [8, 0, -34], rElbow: [-18, 0, -88],
    lHip: [-6, 10, -8], lKnee: [8, 0, 0],
    rHip: [6, -10, 8], rKnee: [8, 0, 0],
  },
  sneak: {
    pelvis: [22, 14, 0], spine: [28, -10, 0], chest: [20, -12, 0], head: [-38, 16, 0],
    lShoulder: [18, 24, 52], lElbow: [-68, 0, 0],
    rShoulder: [-24, -22, -52], rElbow: [-78, 0, 0],
    lHip: [-54, 6, -8], lKnee: [82, 0, 0], lAnkle: [-24, 0, 0],
    rHip: [14, -6, 8], rKnee: [54, 0, 0], rAnkle: [-16, 0, 0],
  },
};

const ENTITY_KIND_LABELS = {
  human: "Human",
  quadruped: "Animal",
  winged: "Winged",
  robot: "Robot",
  vehicle: "Vehicle",
};

const VALID_ENTITY_KINDS = new Set(Object.keys(ENTITY_KIND_LABELS));

function normalizeEntityKind(kind) {
  const k = String(kind || "human").toLowerCase().trim();
  return VALID_ENTITY_KINDS.has(k) ? k : "human";
}

export class Stage3DController {
  constructor(containerEl, onStateChange) {
    this.container = containerEl;
    this.onStateChange = onStateChange || (() => {});
    this.actors = [];
    this.selectedActorIdx = 0;
    this.selectedJoint = "head";
    this.stageMode = "pose";
    this.keyframes = [];
    this.durationSec = 4.0;
    this.currentTime = 0.0;
    this.isPlaying = false;
    this.autoKeyframe = true;
    this.loopPlayback = true;
    this.showJointDotsFlag = false;
    this.lastTick = performance.now();

    // GPU-instanced crowd state for large groups (up to 200 entities)
    this.crowdGroup = null;
    this.crowdConfig = null;
    this.crowdMembers = [];
    this.crowdMeshes = [];
    this._crowdDummy = new THREE.Object3D();

    // Compatibility aliases pointing to selected actor
    this.actorRoot = null;
    this.joints = {};
    this.jointDots = {};
    this.suitMat = null;

    this.camSpherical = { theta: 0.42, phi: 1.24, radius: 5.4 };
    this.camTarget = new THREE.Vector3(0, 1.05, 0);

    this._initThree();
    this._buildStudioSet();
    this.ensureActorSpecs([{ kind: "human", color: ACTOR_COLORS[0] }], false);
    this.selectActor(0, false);
    this.applyPreset("idle", false);
    this.addKeyframe(0.0);
    this._bindEvents();
    this._animate();
  }

  _initThree() {
    this.scene = new THREE.Scene();
    this.scene.background = new THREE.Color(0x0d1118);
    this.scene.fog = new THREE.Fog(0x0d1118, 18, 56);

    const w = Math.max(320, this.container.clientWidth || 640);
    const h = Math.max(240, this.container.clientHeight || 420);
    this.camera = new THREE.PerspectiveCamera(42, w / h, 0.1, 140);
    this._updateCamera();

    this.renderer = new THREE.WebGLRenderer({
      antialias: true,
      preserveDrawingBuffer: true,
      powerPreference: "high-performance",
    });
    this.renderer.setPixelRatio(Math.min(window.devicePixelRatio || 1, 2));
    this.renderer.setSize(w, h);
    this.renderer.shadowMap.enabled = true;
    this.renderer.shadowMap.type = THREE.PCFSoftShadowMap;
    this.container.appendChild(this.renderer.domElement);

    this.raycaster = new THREE.Raycaster();
    this.pointer = new THREE.Vector2();
  }

  _buildStudioSet() {
    const hemi = new THREE.HemisphereLight(0xcfe0ff, 0x201c18, 0.78);
    this.scene.add(hemi);

    const key = new THREE.DirectionalLight(0xffe1b8, 1.9);
    key.position.set(3.8, 5.6, 4.2);
    key.castShadow = true;
    key.shadow.mapSize.set(1024, 1024);
    this.scene.add(key);

    const rim = new THREE.DirectionalLight(0x529dff, 1.1);
    rim.position.set(-4.2, 3.4, -3.8);
    this.scene.add(rim);

    const floor = new THREE.Mesh(
      new THREE.PlaneGeometry(64, 64),
      new THREE.MeshStandardMaterial({ color: 0x161c26, roughness: 0.85, metalness: 0.1 })
    );
    floor.rotation.x = -Math.PI / 2;
    floor.receiveShadow = true;
    this.scene.add(floor);

    const grid = new THREE.GridHelper(36, 36, 0xd49442, 0x253042);
    grid.position.y = 0.005;
    this.scene.add(grid);

    const wallMat = new THREE.MeshStandardMaterial({ color: 0x1b2331, roughness: 0.75, metalness: 0.2 });
    const backWall = new THREE.Mesh(new THREE.BoxGeometry(22.0, 5.4, 0.25), wallMat);
    backWall.position.set(0, 2.7, -9.5);
    backWall.receiveShadow = true;
    this.scene.add(backWall);

    const trimMat = new THREE.MeshStandardMaterial({
      color: 0xd49442,
      emissive: 0x5c360b,
      emissiveIntensity: 0.55,
      roughness: 0.35,
    });
    const archLeft = new THREE.Mesh(new THREE.BoxGeometry(0.18, 4.4, 0.35), trimMat);
    archLeft.position.set(-4.8, 2.2, -9.32);
    this.scene.add(archLeft);
    const archRight = archLeft.clone();
    archRight.position.x = 4.8;
    this.scene.add(archRight);
  }

  _buildHumanoidRig(actorIndex, suitColorHex) {
    const root = new THREE.Group();
    this.scene.add(root);

    const joints = {};
    const dots = {};
    const hitMeshes = [];
    const suitMat = new THREE.MeshStandardMaterial({
      color: suitColorHex,
      roughness: 0.48,
      metalness: 0.25,
    });
    const accentMat = new THREE.MeshStandardMaterial({
      color: 0x202834,
      roughness: 0.55,
      metalness: 0.3,
    });
    const skinMat = new THREE.MeshStandardMaterial({
      color: 0xd8b194,
      roughness: 0.6,
      metalness: 0.05,
    });

    const rigRef = { actorIndex, kind: "human", root, joints, dots, hitMeshes, suitMat, accentMat, skinMat };

    const addJoint = (name, parent, pos) => {
      const g = new THREE.Group();
      g.position.set(pos[0], pos[1], pos[2]);
      g.name = name;
      parent.add(g);
      joints[name] = g;

      const dot = new THREE.Mesh(
        new THREE.SphereGeometry(0.052, 16, 12),
        new THREE.MeshBasicMaterial({ color: name === "head" ? 0xffc66d : 0xff5a4f, depthTest: false })
      );
      dot.renderOrder = 999;
      dot.userData.jointName = name;
      dot.userData.rigRef = rigRef;
      dot.visible = this.showJointDotsFlag && actorIndex === this.selectedActorIdx;
      g.add(dot);
      dots[name] = dot;
      return g;
    };

    const addLimb = (parent, mesh, jointTag) => {
      mesh.castShadow = true;
      mesh.receiveShadow = true;
      mesh.userData.jointName = jointTag;
      mesh.userData.rigRef = rigRef;
      parent.add(mesh);
      hitMeshes.push(mesh);
      return mesh;
    };

    const pelvis = addJoint("pelvis", root, [0, 0.96, 0]);
    const pelvisMesh = new THREE.Mesh(new THREE.CapsuleGeometry(0.125, 0.08, 12, 20), accentMat);
    pelvisMesh.scale.set(1.18, 0.9, 0.85);
    addLimb(pelvis, pelvisMesh, "pelvis");

    const spine = addJoint("spine", pelvis, [0, 0.12, 0]);
    const spineMesh = new THREE.Mesh(new THREE.CylinderGeometry(0.128, 0.115, 0.22, 20), suitMat);
    spineMesh.scale.set(1.1, 1.0, 0.8);
    spineMesh.position.y = 0.11;
    addLimb(spine, spineMesh, "spine");

    const chest = addJoint("chest", spine, [0, 0.22, 0]);
    const chestMesh = new THREE.Mesh(new THREE.CapsuleGeometry(0.155, 0.14, 12, 24), suitMat);
    chestMesh.scale.set(1.22, 1.0, 0.72);
    chestMesh.position.y = 0.15;
    addLimb(chest, chestMesh, "chest");

    const neck = addJoint("neck", chest, [0, 0.3, 0]);
    const neckMesh = new THREE.Mesh(new THREE.CylinderGeometry(0.048, 0.058, 0.11, 16), skinMat);
    neckMesh.position.y = 0.05;
    addLimb(neck, neckMesh, "neck");

    const head = addJoint("head", neck, [0, 0.11, 0]);
    const headMesh = new THREE.Mesh(new THREE.SphereGeometry(0.118, 24, 20), skinMat);
    headMesh.position.y = 0.11;
    headMesh.scale.set(0.88, 1.08, 0.96);
    addLimb(head, headMesh, "head");
    const hairMesh = new THREE.Mesh(
      new THREE.SphereGeometry(0.122, 20, 16, 0, Math.PI * 2, 0, Math.PI * 0.56),
      accentMat
    );
    hairMesh.position.set(0, 0.125, -0.01);
    hairMesh.scale.set(0.9, 1.06, 0.98);
    addLimb(head, hairMesh, "head");

    const buildArm = (side) => {
      const sign = side === "l" ? -1 : 1;
      const sh = addJoint(`${side}Shoulder`, chest, [sign * 0.22, 0.23, 0]);
      addLimb(sh, new THREE.Mesh(new THREE.SphereGeometry(0.06, 16, 12), suitMat), `${side}Shoulder`);
      const upper = new THREE.Mesh(new THREE.CapsuleGeometry(0.046, 0.2, 10, 16), suitMat);
      upper.rotation.z = sign * (Math.PI / 2);
      upper.position.x = sign * 0.135;
      addLimb(sh, upper, `${side}Shoulder`);

      const el = addJoint(`${side}Elbow`, sh, [sign * 0.27, 0, 0]);
      addLimb(el, new THREE.Mesh(new THREE.SphereGeometry(0.042, 14, 10), suitMat), `${side}Elbow`);
      const fore = new THREE.Mesh(new THREE.CapsuleGeometry(0.038, 0.19, 10, 16), suitMat);
      fore.rotation.z = sign * (Math.PI / 2);
      fore.position.x = sign * 0.13;
      addLimb(el, fore, `${side}Elbow`);

      const wr = addJoint(`${side}Wrist`, el, [sign * 0.26, 0, 0]);
      const hand = new THREE.Mesh(new THREE.CapsuleGeometry(0.026, 0.055, 8, 12), skinMat);
      hand.rotation.z = sign * (Math.PI / 2);
      hand.scale.set(1.0, 1.0, 1.35);
      hand.position.x = sign * 0.048;
      addLimb(wr, hand, `${side}Wrist`);
    };
    buildArm("l");
    buildArm("r");

    const buildLeg = (side) => {
      const sign = side === "l" ? -1 : 1;
      const hip = addJoint(`${side}Hip`, pelvis, [sign * 0.1, -0.06, 0]);
      const thigh = new THREE.Mesh(new THREE.CapsuleGeometry(0.064, 0.34, 12, 16), suitMat);
      thigh.position.y = -0.215;
      addLimb(hip, thigh, `${side}Hip`);

      const knee = addJoint(`${side}Knee`, hip, [0, -0.43, 0]);
      addLimb(knee, new THREE.Mesh(new THREE.SphereGeometry(0.052, 14, 12), accentMat), `${side}Knee`);
      const shin = new THREE.Mesh(new THREE.CapsuleGeometry(0.048, 0.34, 12, 16), accentMat);
      shin.position.y = -0.215;
      addLimb(knee, shin, `${side}Knee`);

      const ankle = addJoint(`${side}Ankle`, knee, [0, -0.43, 0]);
      const foot = new THREE.Mesh(new THREE.CapsuleGeometry(0.036, 0.12, 8, 12), accentMat);
      foot.rotation.x = Math.PI / 2;
      foot.scale.set(1.1, 1.0, 0.75);
      foot.position.set(0, -0.025, 0.055);
      addLimb(ankle, foot, `${side}Ankle`);
    };
    buildLeg("l");
    buildLeg("r");

    return rigRef;
  }

  _createRigBoilerplate(actorIndex, suitColorHex, kind) {
    const root = new THREE.Group();
    this.scene.add(root);
    const joints = {};
    const dots = {};
    const hitMeshes = [];
    const suitMat = new THREE.MeshStandardMaterial({ color: suitColorHex, roughness: 0.48, metalness: 0.25 });
    const accentMat = new THREE.MeshStandardMaterial({ color: 0x202834, roughness: 0.55, metalness: 0.3 });
    const skinMat = new THREE.MeshStandardMaterial({ color: 0xd8b194, roughness: 0.6, metalness: 0.08 });
    const rigRef = { actorIndex, kind, root, joints, dots, hitMeshes, suitMat, accentMat, skinMat };

    const addJoint = (name, parent, pos) => {
      const g = new THREE.Group();
      g.position.set(pos[0], pos[1], pos[2]);
      g.name = name;
      parent.add(g);
      joints[name] = g;
      const dot = new THREE.Mesh(
        new THREE.SphereGeometry(0.052, 14, 10),
        new THREE.MeshBasicMaterial({ color: name === "head" ? 0xffc66d : 0xff5a4f, depthTest: false })
      );
      dot.renderOrder = 999;
      dot.userData.jointName = name;
      dot.userData.rigRef = rigRef;
      dot.visible = this.showJointDotsFlag && actorIndex === this.selectedActorIdx;
      g.add(dot);
      dots[name] = dot;
      return g;
    };

    const addLimb = (parent, mesh, jointTag) => {
      mesh.castShadow = true;
      mesh.receiveShadow = true;
      mesh.userData.jointName = jointTag;
      mesh.userData.rigRef = rigRef;
      parent.add(mesh);
      hitMeshes.push(mesh);
      return mesh;
    };

    return { rigRef, root, joints, dots, hitMeshes, suitMat, accentMat, skinMat, addJoint, addLimb };
  }

  _buildQuadrupedRig(actorIndex, suitColorHex) {
    const { rigRef, root, suitMat, accentMat, skinMat, addJoint, addLimb } = this._createRigBoilerplate(
      actorIndex,
      suitColorHex,
      "quadruped"
    );

    const pelvis = addJoint("pelvis", root, [0, 0.72, -0.28]);
    const rump = new THREE.Mesh(new THREE.CapsuleGeometry(0.16, 0.24, 10, 18), suitMat);
    rump.rotation.x = Math.PI / 2;
    addLimb(pelvis, rump, "pelvis");

    // Tail
    const tail = new THREE.Mesh(new THREE.CapsuleGeometry(0.036, 0.42, 8, 12), accentMat);
    tail.position.set(0, 0.14, -0.34);
    tail.rotation.x = -0.9;
    addLimb(pelvis, tail, "pelvis");

    const spine = addJoint("spine", pelvis, [0, 0.02, 0.28]);
    const torso = new THREE.Mesh(new THREE.CapsuleGeometry(0.17, 0.34, 10, 18), suitMat);
    torso.rotation.x = Math.PI / 2;
    addLimb(spine, torso, "spine");

    const chest = addJoint("chest", spine, [0, 0.04, 0.3]);
    const chestMesh = new THREE.Mesh(new THREE.SphereGeometry(0.18, 16, 14), suitMat);
    chestMesh.scale.set(0.95, 1.05, 1.1);
    addLimb(chest, chestMesh, "chest");

    const neck = addJoint("neck", chest, [0, 0.12, 0.16]);
    const neckMesh = new THREE.Mesh(new THREE.CylinderGeometry(0.08, 0.11, 0.24, 14), suitMat);
    neckMesh.position.set(0, 0.09, 0.05);
    neckMesh.rotation.x = 0.45;
    addLimb(neck, neckMesh, "neck");

    const head = addJoint("head", neck, [0, 0.2, 0.12]);
    const skull = new THREE.Mesh(new THREE.SphereGeometry(0.135, 18, 14), suitMat);
    skull.scale.set(0.92, 0.9, 1.2);
    addLimb(head, skull, "head");
    const snout = new THREE.Mesh(new THREE.BoxGeometry(0.12, 0.09, 0.18), skinMat);
    snout.position.set(0, -0.02, 0.16);
    addLimb(head, snout, "head");
    [-1, 1].forEach((s) => {
      const ear = new THREE.Mesh(new THREE.ConeGeometry(0.042, 0.12, 8), accentMat);
      ear.position.set(s * 0.085, 0.12, -0.02);
      ear.rotation.z = -s * 0.2;
      addLimb(head, ear, "head");
    });

    // Front legs mapped onto lShoulder/lElbow/lWrist & rShoulder/rElbow/rWrist
    const buildFrontLeg = (side) => {
      const sign = side === "l" ? -1 : 1;
      const sh = addJoint(`${side}Shoulder`, chest, [sign * 0.15, -0.06, 0.04]);
      const upper = new THREE.Mesh(new THREE.CapsuleGeometry(0.055, 0.28, 8, 12), suitMat);
      upper.position.y = -0.17;
      addLimb(sh, upper, `${side}Shoulder`);
      const el = addJoint(`${side}Elbow`, sh, [0, -0.34, 0]);
      const lower = new THREE.Mesh(new THREE.CapsuleGeometry(0.042, 0.28, 8, 12), accentMat);
      lower.position.y = -0.16;
      addLimb(el, lower, `${side}Elbow`);
      const wr = addJoint(`${side}Wrist`, el, [0, -0.32, 0]);
      const paw = new THREE.Mesh(new THREE.SphereGeometry(0.052, 10, 10), accentMat);
      paw.scale.set(1.0, 0.65, 1.35);
      paw.position.set(0, -0.02, 0.03);
      addLimb(wr, paw, `${side}Wrist`);
    };
    buildFrontLeg("l");
    buildFrontLeg("r");

    // Back legs mapped onto lHip/lKnee/lAnkle & rHip/rKnee/rAnkle
    const buildBackLeg = (side) => {
      const sign = side === "l" ? -1 : 1;
      const hip = addJoint(`${side}Hip`, pelvis, [sign * 0.15, -0.04, -0.06]);
      const thigh = new THREE.Mesh(new THREE.CapsuleGeometry(0.062, 0.28, 8, 12), suitMat);
      thigh.position.y = -0.17;
      addLimb(hip, thigh, `${side}Hip`);
      const knee = addJoint(`${side}Knee`, hip, [0, -0.34, 0]);
      const shin = new THREE.Mesh(new THREE.CapsuleGeometry(0.044, 0.28, 8, 12), accentMat);
      shin.position.y = -0.16;
      addLimb(knee, shin, `${side}Knee`);
      const ankle = addJoint(`${side}Ankle`, knee, [0, -0.32, 0]);
      const paw = new THREE.Mesh(new THREE.SphereGeometry(0.052, 10, 10), accentMat);
      paw.scale.set(1.0, 0.65, 1.35);
      paw.position.set(0, -0.02, 0.03);
      addLimb(ankle, paw, `${side}Ankle`);
    };
    buildBackLeg("l");
    buildBackLeg("r");

    return rigRef;
  }

  _buildWingedRig(actorIndex, suitColorHex) {
    const { rigRef, root, suitMat, accentMat, skinMat, addJoint, addLimb } = this._createRigBoilerplate(
      actorIndex,
      suitColorHex,
      "winged"
    );

    const pelvis = addJoint("pelvis", root, [0, 1.15, -0.12]);
    const tail = new THREE.Mesh(new THREE.ConeGeometry(0.11, 0.72, 10), accentMat);
    tail.rotation.x = -Math.PI / 2;
    tail.position.set(0, 0, -0.42);
    addLimb(pelvis, tail, "pelvis");

    const spine = addJoint("spine", pelvis, [0, 0.04, 0.16]);
    const body = new THREE.Mesh(new THREE.CapsuleGeometry(0.16, 0.42, 10, 18), suitMat);
    body.rotation.x = Math.PI / 2;
    addLimb(spine, body, "spine");

    const chest = addJoint("chest", spine, [0, 0.06, 0.24]);
    const chestMesh = new THREE.Mesh(new THREE.SphereGeometry(0.18, 16, 14), suitMat);
    addLimb(chest, chestMesh, "chest");

    const neck = addJoint("neck", chest, [0, 0.14, 0.16]);
    const neckMesh = new THREE.Mesh(new THREE.CylinderGeometry(0.065, 0.095, 0.34, 14), suitMat);
    neckMesh.position.set(0, 0.12, 0.08);
    neckMesh.rotation.x = 0.55;
    addLimb(neck, neckMesh, "neck");

    const head = addJoint("head", neck, [0, 0.26, 0.18]);
    const skull = new THREE.Mesh(new THREE.SphereGeometry(0.12, 16, 14), suitMat);
    skull.scale.set(0.88, 0.85, 1.25);
    addLimb(head, skull, "head");
    const beak = new THREE.Mesh(new THREE.ConeGeometry(0.065, 0.22, 8), skinMat);
    beak.rotation.x = Math.PI / 2;
    beak.position.set(0, -0.01, 0.19);
    addLimb(head, beak, "head");

    // Large articulated flapping wings on lShoulder/lElbow/lWrist & rShoulder/rElbow/rWrist
    const buildWing = (side) => {
      const sign = side === "l" ? -1 : 1;
      const sh = addJoint(`${side}Shoulder`, chest, [sign * 0.18, 0.06, 0.02]);
      const innerWing = new THREE.Mesh(new THREE.BoxGeometry(0.68, 0.04, 0.42), suitMat);
      innerWing.position.set(sign * 0.34, 0, -0.06);
      addLimb(sh, innerWing, `${side}Shoulder`);
      const el = addJoint(`${side}Elbow`, sh, [sign * 0.68, 0, 0]);
      const outerWing = new THREE.Mesh(new THREE.BoxGeometry(0.64, 0.032, 0.32), accentMat);
      outerWing.position.set(sign * 0.32, 0, -0.08);
      addLimb(el, outerWing, `${side}Elbow`);
      const wr = addJoint(`${side}Wrist`, el, [sign * 0.62, 0, 0]);
      const tip = new THREE.Mesh(new THREE.ConeGeometry(0.12, 0.32, 6), accentMat);
      tip.rotation.z = -sign * (Math.PI / 2);
      tip.position.set(sign * 0.14, 0, -0.06);
      addLimb(wr, tip, `${side}Wrist`);
    };
    buildWing("l");
    buildWing("r");

    // Legs / talons
    const buildTalon = (side) => {
      const sign = side === "l" ? -1 : 1;
      const hip = addJoint(`${side}Hip`, pelvis, [sign * 0.11, -0.1, 0.06]);
      const upper = new THREE.Mesh(new THREE.CapsuleGeometry(0.04, 0.22, 8, 10), accentMat);
      upper.position.y = -0.14;
      addLimb(hip, upper, `${side}Hip`);
      const knee = addJoint(`${side}Knee`, hip, [0, -0.26, 0]);
      const lower = new THREE.Mesh(new THREE.CapsuleGeometry(0.03, 0.22, 8, 10), skinMat);
      lower.position.y = -0.12;
      addLimb(knee, lower, `${side}Knee`);
      const ankle = addJoint(`${side}Ankle`, knee, [0, -0.24, 0]);
      const claw = new THREE.Mesh(new THREE.BoxGeometry(0.09, 0.04, 0.14), skinMat);
      claw.position.set(0, -0.02, 0.04);
      addLimb(ankle, claw, `${side}Ankle`);
    };
    buildTalon("l");
    buildTalon("r");

    return rigRef;
  }

  _buildRobotRig(actorIndex, suitColorHex) {
    const { rigRef, root, suitMat, accentMat, addJoint, addLimb } = this._createRigBoilerplate(
      actorIndex,
      suitColorHex,
      "robot"
    );
    suitMat.metalness = 0.72;
    suitMat.roughness = 0.28;
    const glowMat = new THREE.MeshStandardMaterial({
      color: 0x5be4ff,
      emissive: 0x1aa6d9,
      emissiveIntensity: 0.9,
      roughness: 0.2,
    });

    const pelvis = addJoint("pelvis", root, [0, 0.98, 0]);
    addLimb(pelvis, new THREE.Mesh(new THREE.BoxGeometry(0.36, 0.18, 0.24), accentMat), "pelvis");

    const spine = addJoint("spine", pelvis, [0, 0.14, 0]);
    const waist = new THREE.Mesh(new THREE.CylinderGeometry(0.12, 0.14, 0.22, 8), accentMat);
    waist.position.y = 0.11;
    addLimb(spine, waist, "spine");

    const chest = addJoint("chest", spine, [0, 0.22, 0]);
    const torso = new THREE.Mesh(new THREE.BoxGeometry(0.48, 0.38, 0.3), suitMat);
    torso.position.y = 0.18;
    addLimb(chest, torso, "chest");
    const core = new THREE.Mesh(new THREE.CylinderGeometry(0.075, 0.075, 0.04, 16), glowMat);
    core.rotation.x = Math.PI / 2;
    core.position.set(0, 0.2, 0.155);
    addLimb(chest, core, "chest");

    const neck = addJoint("neck", chest, [0, 0.38, 0]);
    const neckCyl = new THREE.Mesh(new THREE.CylinderGeometry(0.06, 0.07, 0.1, 10), accentMat);
    neckCyl.position.y = 0.04;
    addLimb(neck, neckCyl, "neck");

    const head = addJoint("head", neck, [0, 0.1, 0]);
    const helm = new THREE.Mesh(new THREE.BoxGeometry(0.24, 0.22, 0.24), suitMat);
    helm.position.y = 0.11;
    addLimb(head, helm, "head");
    const visor = new THREE.Mesh(new THREE.BoxGeometry(0.21, 0.065, 0.05), glowMat);
    visor.position.set(0, 0.12, 0.115);
    addLimb(head, visor, "head");

    const buildArm = (side) => {
      const sign = side === "l" ? -1 : 1;
      const sh = addJoint(`${side}Shoulder`, chest, [sign * 0.3, 0.28, 0]);
      addLimb(sh, new THREE.Mesh(new THREE.BoxGeometry(0.16, 0.16, 0.18), suitMat), `${side}Shoulder`);
      const upper = new THREE.Mesh(new THREE.BoxGeometry(0.26, 0.11, 0.11), accentMat);
      upper.position.x = sign * 0.15;
      addLimb(sh, upper, `${side}Shoulder`);
      const el = addJoint(`${side}Elbow`, sh, [sign * 0.3, 0, 0]);
      const fore = new THREE.Mesh(new THREE.BoxGeometry(0.26, 0.12, 0.12), suitMat);
      fore.position.x = sign * 0.14;
      addLimb(el, fore, `${side}Elbow`);
      const wr = addJoint(`${side}Wrist`, el, [sign * 0.28, 0, 0]);
      const claw = new THREE.Mesh(new THREE.BoxGeometry(0.1, 0.09, 0.12), accentMat);
      claw.position.x = sign * 0.05;
      addLimb(wr, claw, `${side}Wrist`);
    };
    buildArm("l");
    buildArm("r");

    const buildLeg = (side) => {
      const sign = side === "l" ? -1 : 1;
      const hip = addJoint(`${side}Hip`, pelvis, [sign * 0.13, -0.08, 0]);
      const thigh = new THREE.Mesh(new THREE.BoxGeometry(0.15, 0.42, 0.16), suitMat);
      thigh.position.y = -0.22;
      addLimb(hip, thigh, `${side}Hip`);
      const knee = addJoint(`${side}Knee`, hip, [0, -0.44, 0]);
      const shin = new THREE.Mesh(new THREE.BoxGeometry(0.14, 0.42, 0.17), accentMat);
      shin.position.y = -0.21;
      addLimb(knee, shin, `${side}Knee`);
      const ankle = addJoint(`${side}Ankle`, knee, [0, -0.43, 0]);
      const boot = new THREE.Mesh(new THREE.BoxGeometry(0.16, 0.09, 0.26), suitMat);
      boot.position.set(0, -0.02, 0.05);
      addLimb(ankle, boot, `${side}Ankle`);
    };
    buildLeg("l");
    buildLeg("r");

    return rigRef;
  }

  _buildVehicleRig(actorIndex, suitColorHex) {
    const { rigRef, root, suitMat, accentMat, addJoint, addLimb } = this._createRigBoilerplate(
      actorIndex,
      suitColorHex,
      "vehicle"
    );
    suitMat.metalness = 0.65;
    suitMat.roughness = 0.26;
    const glassMat = new THREE.MeshStandardMaterial({
      color: 0x6ecbff,
      emissive: 0x164a72,
      emissiveIntensity: 0.45,
      roughness: 0.15,
      metalness: 0.8,
    });

    const pelvis = addJoint("pelvis", root, [0, 0.36, 0]);
    const chassis = new THREE.Mesh(new THREE.BoxGeometry(0.88, 0.28, 1.85), suitMat);
    addLimb(pelvis, chassis, "pelvis");

    const spine = addJoint("spine", pelvis, [0, 0.14, 0]);
    const hood = new THREE.Mesh(new THREE.BoxGeometry(0.82, 0.14, 1.55), suitMat);
    hood.position.y = 0.05;
    addLimb(spine, hood, "spine");

    const chest = addJoint("chest", spine, [0, 0.14, -0.08]);
    const cabin = new THREE.Mesh(new THREE.BoxGeometry(0.74, 0.3, 0.88), glassMat);
    cabin.position.y = 0.14;
    addLimb(chest, cabin, "chest");

    const neck = addJoint("neck", chest, [0, 0.28, 0.12]);
    const head = addJoint("head", neck, [0, 0.06, 0.05]);
    const beacon = new THREE.Mesh(new THREE.BoxGeometry(0.42, 0.06, 0.18), accentMat);
    addLimb(head, beacon, "head");

    // 4 wheels / thrusters mapped onto shoulders & hips so steering/tilt works cleanly
    const wheelGeo = new THREE.CylinderGeometry(0.2, 0.2, 0.16, 16);
    wheelGeo.rotateZ(Math.PI / 2);
    const makeWheel = (name, sub1, sub2, parent, pos) => {
      const j = addJoint(name, parent, pos);
      addLimb(j, new THREE.Mesh(wheelGeo, accentMat), name);
      const j1 = addJoint(sub1, j, [0, 0, 0]);
      addJoint(sub2, j1, [0, 0, 0]);
    };
    makeWheel("lShoulder", "lElbow", "lWrist", pelvis, [-0.48, -0.14, 0.58]);
    makeWheel("rShoulder", "rElbow", "rWrist", pelvis, [0.48, -0.14, 0.58]);
    makeWheel("lHip", "lKnee", "lAnkle", pelvis, [-0.48, -0.14, -0.58]);
    makeWheel("rHip", "rKnee", "rAnkle", pelvis, [0.48, -0.14, -0.58]);

    return rigRef;
  }

  _buildEntityRig(actorIndex, suitColorHex, kind = "human") {
    const k = normalizeEntityKind(kind);
    if (k === "quadruped") return this._buildQuadrupedRig(actorIndex, suitColorHex);
    if (k === "winged") return this._buildWingedRig(actorIndex, suitColorHex);
    if (k === "robot") return this._buildRobotRig(actorIndex, suitColorHex);
    if (k === "vehicle") return this._buildVehicleRig(actorIndex, suitColorHex);
    return this._buildHumanoidRig(actorIndex, suitColorHex);
  }

  clearCrowd() {
    if (this.crowdGroup) {
      this.scene.remove(this.crowdGroup);
      this.crowdGroup.traverse((obj) => {
        if (obj.geometry) obj.geometry.dispose();
        if (obj.material) obj.material.dispose();
      });
      this.crowdGroup = null;
    }
    this.crowdConfig = null;
    this.crowdMembers = [];
    this.crowdMeshes = [];
  }

  setCrowdConfig(cfg) {
    this.clearCrowd();
    if (!cfg || !cfg.extraCount || cfg.extraCount <= 0) return;

    const extraCount = Math.max(0, Math.min(200, Math.floor(Number(cfg.extraCount) || 0)));
    if (extraCount <= 0) return;

    const kind = normalizeEntityKind(cfg.kind || "human");
    const formation = String(cfg.formation || "grid");
    const action = String(cfg.action || "march");
    const baseColor = cfg.color || ACTOR_COLORS[0];

    const group = new THREE.Group();
    this.scene.add(group);

    let bodyGeo;
    let accentGeo;
    if (kind === "quadruped") {
      bodyGeo = new THREE.CapsuleGeometry(0.16, 0.44, 6, 10);
      bodyGeo.rotateX(Math.PI / 2);
      accentGeo = new THREE.SphereGeometry(0.13, 10, 8);
    } else if (kind === "winged") {
      bodyGeo = new THREE.BoxGeometry(1.15, 0.05, 0.34);
      accentGeo = new THREE.ConeGeometry(0.12, 0.46, 8);
      accentGeo.rotateX(Math.PI / 2);
    } else if (kind === "robot") {
      bodyGeo = new THREE.BoxGeometry(0.42, 0.88, 0.28);
      accentGeo = new THREE.BoxGeometry(0.24, 0.22, 0.24);
    } else if (kind === "vehicle") {
      bodyGeo = new THREE.BoxGeometry(0.84, 0.32, 1.55);
      accentGeo = new THREE.BoxGeometry(0.66, 0.24, 0.72);
    } else {
      bodyGeo = new THREE.CapsuleGeometry(0.17, 0.72, 6, 10);
      accentGeo = new THREE.SphereGeometry(0.13, 10, 8);
    }

    const bodyMat = new THREE.MeshStandardMaterial({
      color: 0xffffff,
      roughness: kind === "robot" || kind === "vehicle" ? 0.3 : 0.55,
      metalness: kind === "robot" || kind === "vehicle" ? 0.65 : 0.2,
    });
    const accentMat = new THREE.MeshStandardMaterial({
      color: kind === "human" ? 0xd8b194 : 0x263142,
      roughness: 0.5,
      metalness: 0.25,
    });

    const bodyInst = new THREE.InstancedMesh(bodyGeo, bodyMat, extraCount);
    const accentInst = new THREE.InstancedMesh(accentGeo, accentMat, extraCount);
    bodyInst.castShadow = false;
    bodyInst.receiveShadow = true;
    accentInst.castShadow = false;
    group.add(bodyInst);
    group.add(accentInst);

    const cols = Math.max(4, Math.ceil(Math.sqrt(extraCount * 1.45)));
    const spacingX = kind === "vehicle" ? 1.65 : kind === "winged" ? 1.55 : 0.95;
    const spacingZ = kind === "vehicle" ? 2.15 : kind === "winged" ? 1.35 : 0.98;
    const members = [];
    const tmpColor = new THREE.Color();

    for (let i = 0; i < extraCount; i++) {
      let x = 0;
      let y = 0;
      let z = 0;
      let ry = 0;

      if (formation === "circle") {
        const ring = Math.floor(i / 18);
        const posInRing = i % 18;
        const perRing = Math.min(18, extraCount - ring * 18);
        const ang = (posInRing / Math.max(1, perRing)) * Math.PI * 2 + ring * 0.2;
        const rad = 2.6 + ring * 1.25;
        x = Math.sin(ang) * rad;
        z = Math.cos(ang) * rad - 1.2;
        ry = -ang + Math.PI;
      } else if (formation === "flock" || kind === "winged") {
        const row = Math.floor(i / cols);
        const col = i % cols;
        x = (col - (cols - 1) / 2) * spacingX + ((row % 2) * 0.45);
        z = -1.6 - row * spacingZ;
        y = 1.35 + (i % 5) * 0.38;
        ry = 0;
      } else {
        const row = Math.floor(i / cols);
        const col = i % cols;
        x = (col - (cols - 1) / 2) * spacingX + ((i % 3) - 1) * 0.14;
        z = -1.6 - row * spacingZ + ((col % 2) * 0.22);
        ry = ((i % 5) - 2) * 0.08;
      }

      const scale = 0.88 + ((i * 37) % 24) / 100;
      const phase = ((i * 53) % 100) / 100 * Math.PI * 2;
      members.push({ x, y, z, ry, scale, phase });

      const hex = i % 3 === 0 ? baseColor : ACTOR_COLORS[i % ACTOR_COLORS.length];
      tmpColor.set(hex);
      bodyInst.setColorAt(i, tmpColor);
    }
    if (bodyInst.instanceColor) bodyInst.instanceColor.needsUpdate = true;

    this.crowdGroup = group;
    this.crowdConfig = { extraCount, totalCount: this.actors.length + extraCount, kind, formation, action, color: baseColor };
    this.crowdMembers = members;
    this.crowdMeshes = [bodyInst, accentInst];
    this._updateCrowdAnimation(this.currentTime);
  }

  _updateCrowdAnimation(tSec) {
    if (!this.crowdConfig || !this.crowdMeshes.length || !this.crowdMembers.length) return;
    const [bodyInst, accentInst] = this.crowdMeshes;
    const { kind, action } = this.crowdConfig;
    const dummy = this._crowdDummy;
    const dur = Math.max(0.5, this.durationSec || 4);
    const frac = Math.max(0, Math.min(1, tSec / dur));

    const moveZ = action === "march" || action === "run" || action === "charge" ? frac * 2.4 : 0;
    const moveX = action === "right" ? frac * 2.6 : action === "left" ? -frac * 2.6 : 0;

    for (let i = 0; i < this.crowdMembers.length; i++) {
      const m = this.crowdMembers[i];
      const wave = Math.sin(tSec * 5.0 + m.phase);
      let bobY = 0;
      let bankZ = 0;
      let pitchX = 0;
      if (action === "jump" || action === "cheer") {
        bobY = Math.abs(Math.sin(tSec * 4.2 + m.phase)) * 0.65;
      } else if (action === "fly" || kind === "winged") {
        bobY = Math.sin(tSec * 4.5 + m.phase) * 0.35;
        bankZ = Math.sin(tSec * 3.0 + m.phase) * 0.25;
      } else if (action === "dance") {
        bobY = Math.abs(wave) * 0.22;
        bankZ = wave * 0.16;
      } else if (action === "march" || action === "run" || action === "charge") {
        bobY = Math.abs(wave) * (kind === "vehicle" ? 0.04 : 0.14);
        pitchX = kind === "vehicle" ? 0 : 0.08;
      } else {
        bobY = Math.sin(tSec * 2.2 + m.phase) * 0.05;
      }

      const baseH = kind === "human" || kind === "robot" ? 0.88 : kind === "quadruped" ? 0.56 : kind === "vehicle" ? 0.32 : 0;
      const px = m.x + moveX;
      const py = m.y + baseH * m.scale + bobY;
      const pz = m.z + moveZ;

      dummy.position.set(px, py, pz);
      dummy.rotation.set(pitchX, m.ry + (action === "dance" ? wave * 0.25 : 0), bankZ);
      dummy.scale.setScalar(m.scale);
      dummy.updateMatrix();
      bodyInst.setMatrixAt(i, dummy.matrix);

      // Accent (head / nose / cockpit)
      if (kind === "quadruped") {
        dummy.position.set(px, py + 0.14 * m.scale, pz + 0.36 * m.scale);
      } else if (kind === "winged") {
        dummy.position.set(px, py + 0.04 * m.scale, pz + 0.26 * m.scale);
      } else if (kind === "vehicle") {
        dummy.position.set(px, py + 0.24 * m.scale, pz - 0.08 * m.scale);
      } else {
        dummy.position.set(px, py + 0.58 * m.scale, pz);
      }
      dummy.updateMatrix();
      accentInst.setMatrixAt(i, dummy.matrix);
    }
    bodyInst.instanceMatrix.needsUpdate = true;
    accentInst.instanceMatrix.needsUpdate = true;
  }

  getTotalEntityCount() {
    return this.actors.length + (this.crowdConfig ? this.crowdConfig.extraCount : 0);
  }

  getEntityLabel(idx) {
    const rig = this.actors[idx];
    const kindLabel = rig ? ENTITY_KIND_LABELS[rig.kind] || "Entity" : "Entity";
    return `Entity ${idx + 1} (${kindLabel})`;
  }

  ensureActorSpecs(specs, emit = false) {
    const safeSpecs = Array.isArray(specs) && specs.length
      ? specs.slice(0, 12).map((s, idx) => ({
          kind: normalizeEntityKind(s && s.kind ? s.kind : "human"),
          color: (s && s.color) || ACTOR_COLORS[idx % ACTOR_COLORS.length],
        }))
      : [{ kind: "human", color: ACTOR_COLORS[0] }];

    const target = safeSpecs.length;

    // Rebuild any actor whose entity kind changed
    for (let idx = 0; idx < Math.min(this.actors.length, target); idx++) {
      const wantKind = safeSpecs[idx].kind;
      if (this.actors[idx].kind !== wantKind) {
        const old = this.actors[idx];
        const prevPos = old.root.position.clone();
        const prevRot = old.root.rotation.clone();
        const prevScale = old.root.scale.clone();
        this.scene.remove(old.root);
        const rebuilt = this._buildEntityRig(idx, safeSpecs[idx].color, wantKind);
        rebuilt.root.position.copy(prevPos);
        rebuilt.root.rotation.copy(prevRot);
        rebuilt.root.scale.copy(prevScale);
        this.actors[idx] = rebuilt;
        if (wantKind === "human" || wantKind === "robot") {
          this._applyPresetToRig(rebuilt, "idle");
        }
      }
    }

    while (this.actors.length < target) {
      const idx = this.actors.length;
      const spec = safeSpecs[idx];
      const rig = this._buildEntityRig(idx, spec.color, spec.kind);
      if (idx > 0) {
        const spread = idx % 2 === 1 ? Math.ceil(idx / 2) * 1.15 : -Math.ceil(idx / 2) * 1.15;
        rig.root.position.set(spread, 0, -0.25 * (idx % 3));
      }
      this.actors.push(rig);
      if (spec.kind === "human" || spec.kind === "robot") {
        this._applyPresetToRig(rig, "idle");
      }
    }
    while (this.actors.length > target) {
      const removed = this.actors.pop();
      this.scene.remove(removed.root);
    }
    this.actors.forEach((a, i) => {
      a.actorIndex = i;
    });
    if (this.selectedActorIdx >= this.actors.length) {
      this.selectActor(this.actors.length - 1, false);
    } else {
      this._refreshSelectedAliases();
    }
    this.setShowJoints(this.showJointDotsFlag);
    if (emit) {
      this.onStateChange({ type: "actors_changed", count: this.actors.length, totalCount: this.getTotalEntityCount(), selected: this.selectedActorIdx });
    }
    return this.actors.length;
  }

  ensureActorCount(count, emit = false) {
    const target = Math.max(1, Math.min(12, Number(count) || 1));
    const specs = Array.from({ length: target }, (_, idx) => ({
      kind: this.actors[idx] ? this.actors[idx].kind : "human",
      color: this.actors[idx] ? "#" + this.actors[idx].suitMat.color.getHexString() : ACTOR_COLORS[idx % ACTOR_COLORS.length],
    }));
    return this.ensureActorSpecs(specs, emit);
  }

  addActor(kind = "human") {
    const safeKind = normalizeEntityKind(kind);
    const specs = this.actors.map((a, idx) => ({
      kind: a.kind,
      color: "#" + a.suitMat.color.getHexString(),
    }));
    specs.push({ kind: safeKind, color: ACTOR_COLORS[specs.length % ACTOR_COLORS.length] });
    const nextCount = this.ensureActorSpecs(specs, false);
    this.selectActor(nextCount - 1, true);
    const newSnap = this._exportSingleActorSnap(nextCount - 1);
    this.keyframes.forEach((kf) => {
      if (!Array.isArray(kf.actors)) {
        kf.actors = [this._exportSingleActorSnap(0)];
      }
      while (kf.actors.length < nextCount) {
        kf.actors.push(JSON.parse(JSON.stringify(newSnap)));
      }
    });
    this.recordAutoKeyframeIfEnabled();
    this.onStateChange({ type: "actors_changed", count: this.actors.length, totalCount: this.getTotalEntityCount(), selected: this.selectedActorIdx });
    return nextCount;
  }

  removeLastActor() {
    if (this.actors.length <= 1) return 1;
    const nextCount = this.ensureActorCount(this.actors.length - 1, false);
    this.keyframes.forEach((kf) => {
      if (Array.isArray(kf.actors) && kf.actors.length > nextCount) {
        kf.actors = kf.actors.slice(0, nextCount);
      }
    });
    this.recordAutoKeyframeIfEnabled();
    this.onStateChange({ type: "actors_changed", count: this.actors.length, selected: this.selectedActorIdx });
    return this.actors.length;
  }

  _refreshSelectedAliases() {
    const actor = this.actors[this.selectedActorIdx] || this.actors[0];
    if (!actor) return;
    this.actorRoot = actor.root;
    this.joints = actor.joints;
    this.jointDots = actor.dots;
    this.suitMat = actor.suitMat;
  }

  selectActor(idx, emit = true) {
    const safe = Math.max(0, Math.min(this.actors.length - 1, Number(idx) || 0));
    this.selectedActorIdx = safe;
    this._refreshSelectedAliases();
    this.setShowJoints(this.showJointDotsFlag);
    Object.entries(this.jointDots).forEach(([k, dot]) => {
      dot.material.color.setHex(k === this.selectedJoint ? 0xffc66d : 0xff5a4f);
      dot.scale.setScalar(k === this.selectedJoint ? 1.35 : 1.0);
    });
    if (emit) {
      this.onStateChange({ type: "actor_selected", actorIndex: safe, count: this.actors.length });
    }
  }

  _applyPresetToRig(rig, presetName) {
    const key = POSE_ALIASES[presetName] || presetName;
    const preset = POSE_PRESETS[key] || POSE_PRESETS.idle;
    JOINT_ORDER.forEach((name) => {
      const deg = preset[name] || [0, 0, 0];
      const j = rig.joints[name];
      if (j) j.rotation.set(deg[0] * DEG, deg[1] * DEG, deg[2] * DEG);
    });
  }

  _updateCamera() {
    const { theta, phi, radius } = this.camSpherical;
    const x = this.camTarget.x + radius * Math.sin(phi) * Math.sin(theta);
    const y = this.camTarget.y + radius * Math.cos(phi);
    const z = this.camTarget.z + radius * Math.sin(phi) * Math.cos(theta);
    this.camera.position.set(x, y, z);
    this.camera.lookAt(this.camTarget);
  }

  resetCamera() {
    const total = this.getTotalEntityCount();
    const extraR = total > 8 ? Math.min(11.0, 3.2 + Math.sqrt(total) * 0.65) : Math.max(0, (this.actors.length - 1) * 0.65);
    this.camSpherical = { theta: 0.42, phi: total > 8 ? 1.12 : 1.24, radius: Math.min(18.0, 5.4 + extraR) };
    this.camTarget.set(0, total > 8 ? 1.15 : 1.05, total > 8 ? -2.2 : 0);
    this._updateCamera();
  }

  setStageMode(mode) {
    this.stageMode = mode;
  }

  setActorColor(hex, actorIdx = this.selectedActorIdx) {
    const rig = this.actors[actorIdx] || this.actors[0];
    if (rig && rig.suitMat) rig.suitMat.color.set(hex);
  }

  setShowJoints(visible) {
    this.showJointDotsFlag = Boolean(visible);
    this.actors.forEach((rig, idx) => {
      const show = this.showJointDotsFlag && idx === this.selectedActorIdx;
      Object.values(rig.dots).forEach((d) => {
        d.visible = show;
      });
    });
  }

  selectJoint(name) {
    if (!this.joints[name]) return;
    this.selectedJoint = name;
    Object.entries(this.jointDots).forEach(([k, dot]) => {
      dot.material.color.setHex(k === name ? 0xffc66d : 0xff5a4f);
      dot.scale.setScalar(k === name ? 1.35 : 1.0);
    });
    this.onStateChange({ type: "joint_selected", joint: name });
  }

  getJointRotationDeg(name, actorIdx = this.selectedActorIdx) {
    const rig = this.actors[actorIdx] || this.actors[0];
    const j = rig && rig.joints[name || this.selectedJoint];
    if (!j) return [0, 0, 0];
    return [
      Math.round(j.rotation.x * RAD),
      Math.round(j.rotation.y * RAD),
      Math.round(j.rotation.z * RAD),
    ];
  }

  setJointRotationDeg(name, rx, ry, rz, actorIdx = this.selectedActorIdx) {
    const rig = this.actors[actorIdx] || this.actors[0];
    const j = rig && rig.joints[name || this.selectedJoint];
    if (!j) return;
    j.rotation.set(rx * DEG, ry * DEG, rz * DEG);
  }

  getRootTransform(actorIdx = this.selectedActorIdx) {
    const rig = this.actors[actorIdx] || this.actors[0];
    const r = rig.root;
    return {
      px: Number(r.position.x.toFixed(2)),
      py: Number(r.position.y.toFixed(2)),
      pz: Number(r.position.z.toFixed(2)),
      rx: Math.round(r.rotation.x * RAD),
      ry: Math.round(r.rotation.y * RAD),
      rz: Math.round(r.rotation.z * RAD),
      sc: Number(r.scale.x.toFixed(2)),
    };
  }

  setRootTransform({ px, py, pz, rx, ry, rz, sc }, actorIdx = this.selectedActorIdx) {
    const rig = this.actors[actorIdx] || this.actors[0];
    if (!rig) return;
    const r = rig.root;
    if (px !== undefined) r.position.x = px;
    if (py !== undefined) r.position.y = py;
    if (pz !== undefined) r.position.z = pz;
    if (rx !== undefined) r.rotation.x = rx * DEG;
    if (ry !== undefined) r.rotation.y = ry * DEG;
    if (rz !== undefined) r.rotation.z = rz * DEG;
    if (sc !== undefined) r.scale.setScalar(sc);
  }

  applyPreset(presetName, recordUndo = true) {
    const rig = this.actors[this.selectedActorIdx] || this.actors[0];
    if (!rig) return;
    this._applyPresetToRig(rig, presetName);
    if (recordUndo) {
      this.recordAutoKeyframeIfEnabled();
      this.onStateChange({ type: "pose_changed", preset: presetName });
    }
  }

  setDuration(sec, silent = false) {
    const val = Math.max(2, Math.min(300, Number(sec) || 4));
    const prevDur = this.durationSec || 4;
    if (Math.abs(val - prevDur) > 0.01 && this.keyframes.length > 1) {
      const ratio = val / prevDur;
      this.keyframes.forEach((kf) => {
        kf.time = Number(Math.min(val, Math.max(0, kf.time * ratio)).toFixed(2));
      });
    }
    this.durationSec = val;
    if (this.currentTime > val) {
      this.seekToTime(val);
    }
    this.onStateChange({ type: "keyframes_changed", skipTranscribe: Boolean(silent) });
  }

  _exportSingleActorSnap(actorIdx) {
    const rig = this.actors[actorIdx];
    const jointsDeg = {};
    JOINT_ORDER.forEach((name) => {
      jointsDeg[name] = this.getJointRotationDeg(name, actorIdx);
    });
    return {
      kind: rig ? rig.kind : "human",
      root: this.getRootTransform(actorIdx),
      joints: jointsDeg,
      color: "#" + rig.suitMat.color.getHexString(),
    };
  }

  _applySingleActorSnap(actorIdx, snap) {
    if (!snap || !this.actors[actorIdx]) return;
    if (snap.root) this.setRootTransform(snap.root, actorIdx);
    if (snap.color) this.setActorColor(snap.color, actorIdx);
    if (snap.joints) {
      Object.entries(snap.joints).forEach(([name, deg]) => {
        this.setJointRotationDeg(name, deg[0] || 0, deg[1] || 0, deg[2] || 0, actorIdx);
      });
    }
  }

  exportPoseSnapshot() {
    const actorsSnaps = this.actors.map((_, idx) => this._exportSingleActorSnap(idx));
    return {
      ...actorsSnaps[0],
      actors: actorsSnaps,
      crowd: this.crowdConfig ? { ...this.crowdConfig } : null,
    };
  }

  applyPoseSnapshot(snap) {
    if (!snap) return;
    const prevCount = this.actors.length;
    const prevKinds = this.actors.map((a) => a.kind).join(",");
    if (Array.isArray(snap.actors) && snap.actors.length > 0) {
      const specs = snap.actors.map((aSnap, idx) => ({
        kind: (aSnap && aSnap.kind) || (this.actors[idx] && this.actors[idx].kind) || "human",
        color: (aSnap && aSnap.color) || ACTOR_COLORS[idx % ACTOR_COLORS.length],
      }));
      this.ensureActorSpecs(specs, false);
      snap.actors.forEach((aSnap, idx) => this._applySingleActorSnap(idx, aSnap));
      if (this.actors.length !== prevCount || this.actors.map((a) => a.kind).join(",") !== prevKinds) {
        this.onStateChange({ type: "actors_changed", count: this.actors.length, totalCount: this.getTotalEntityCount(), selected: this.selectedActorIdx });
      }
    } else {
      const specs = [{ kind: snap.kind || (this.actors[0] && this.actors[0].kind) || "human", color: snap.color || ACTOR_COLORS[0] }];
      this.ensureActorSpecs(specs, false);
      this._applySingleActorSnap(0, snap);
      if (this.actors.length !== prevCount || this.actors.map((a) => a.kind).join(",") !== prevKinds) {
        this.onStateChange({ type: "actors_changed", count: this.actors.length, totalCount: this.getTotalEntityCount(), selected: this.selectedActorIdx });
      }
    }
    if (snap.crowd !== undefined) {
      if (!snap.crowd && this.crowdConfig) {
        this.clearCrowd();
      } else if (snap.crowd && (!this.crowdConfig || this.crowdConfig.extraCount !== snap.crowd.extraCount || this.crowdConfig.kind !== snap.crowd.kind)) {
        this.setCrowdConfig(snap.crowd);
      }
    }
  }

  _posesSignificantlyDifferent(a, b) {
    if (!a || !b) return true;
    const listA = Array.isArray(a.actors) ? a.actors : [a];
    const listB = Array.isArray(b.actors) ? b.actors : [b];
    if (listA.length !== listB.length) return true;
    for (let k = 0; k < listA.length; k++) {
      const ar = listA[k].root || {};
      const br = listB[k].root || {};
      if (
        Math.abs((ar.px || 0) - (br.px || 0)) > 0.06 ||
        Math.abs((ar.py || 0) - (br.py || 0)) > 0.06 ||
        Math.abs((ar.pz || 0) - (br.pz || 0)) > 0.06 ||
        Math.abs((ar.rx || 0) - (br.rx || 0)) > 4 ||
        Math.abs((ar.ry || 0) - (br.ry || 0)) > 4 ||
        Math.abs((ar.sc || 1) - (br.sc || 1)) > 0.04
      ) {
        return true;
      }
      const aj = listA[k].joints || {};
      const bj = listB[k].joints || {};
      for (const name of JOINT_ORDER) {
        const va = aj[name] || [0, 0, 0];
        const vb = bj[name] || [0, 0, 0];
        if (
          Math.abs((va[0] || 0) - (vb[0] || 0)) > 5 ||
          Math.abs((va[1] || 0) - (vb[1] || 0)) > 5 ||
          Math.abs((va[2] || 0) - (vb[2] || 0)) > 5
        ) {
          return true;
        }
      }
    }
    return false;
  }

  recordAutoKeyframeIfEnabled() {
    if (this.autoKeyframe && !this.isPlaying) {
      this.addKeyframe(this.currentTime);
    }
  }

  commitPoseEdit() {
    this.recordAutoKeyframeIfEnabled();
    this.onStateChange({ type: "pose_changed" });
  }

  addKeyframe(timeOpt) {
    const t = Number((timeOpt !== undefined ? timeOpt : this.currentTime).toFixed(2));
    const snapshot = this.exportPoseSnapshot();
    const existingIdx = this.keyframes.findIndex((kf) => Math.abs(kf.time - t) < 0.04);
    if (existingIdx >= 0) {
      this.keyframes[existingIdx] = { time: t, ...snapshot };
    } else {
      this.keyframes.push({ time: t, ...snapshot });
      this.keyframes.sort((a, b) => a.time - b.time);
    }
    this.onStateChange({ type: "keyframes_changed" });
  }

  deleteKeyframeAtCurrentTime() {
    if (this.keyframes.length <= 1) return;
    let bestIdx = 0;
    let bestDist = Infinity;
    this.keyframes.forEach((kf, idx) => {
      const d = Math.abs(kf.time - this.currentTime);
      if (d < bestDist) {
        bestDist = d;
        bestIdx = idx;
      }
    });
    if (bestDist <= 0.3) {
      this.keyframes.splice(bestIdx, 1);
      this.onStateChange({ type: "keyframes_changed" });
    }
  }

  seekToTime(tSec) {
    this.currentTime = Math.max(0, Math.min(this.durationSec, tSec));
    if (this.keyframes.length === 0) {
      this._updateCrowdAnimation(this.currentTime);
      return;
    }
    if (this.keyframes.length === 1 || this.currentTime <= this.keyframes[0].time) {
      this.applyPoseSnapshot(this.keyframes[0]);
      this._updateCrowdAnimation(this.currentTime);
      return;
    }
    if (this.currentTime >= this.keyframes[this.keyframes.length - 1].time) {
      this.applyPoseSnapshot(this.keyframes[this.keyframes.length - 1]);
      this._updateCrowdAnimation(this.currentTime);
      return;
    }

    let prev = this.keyframes[0];
    let next = this.keyframes[this.keyframes.length - 1];
    for (let i = 0; i < this.keyframes.length - 1; i++) {
      if (this.currentTime >= this.keyframes[i].time && this.currentTime <= this.keyframes[i + 1].time) {
        prev = this.keyframes[i];
        next = this.keyframes[i + 1];
        break;
      }
    }

    const span = Math.max(0.001, next.time - prev.time);
    const alpha = (this.currentTime - prev.time) / span;
    const smooth = alpha * alpha * (3 - 2 * alpha);
    const lerp = (a, b) => a + (b - a) * smooth;

    const listPrev = Array.isArray(prev.actors) ? prev.actors : [prev];
    const listNext = Array.isArray(next.actors) ? next.actors : [next];
    const maxActors = Math.max(listPrev.length, listNext.length);
    if (this.actors.length !== maxActors) {
      this.ensureActorCount(maxActors, false);
    }

    for (let idx = 0; idx < maxActors; idx++) {
      const aSnap = listPrev[idx] || listPrev[0];
      const bSnap = listNext[idx] || listNext[0] || aSnap;
      const ar = aSnap.root || { px: 0, py: 0, pz: 0, rx: 0, ry: 0, rz: 0, sc: 1 };
      const br = bSnap.root || ar;
      if (aSnap.color) this.setActorColor(aSnap.color, idx);
      this.setRootTransform(
        {
          px: lerp(ar.px || 0, br.px || 0),
          py: lerp(ar.py || 0, br.py || 0),
          pz: lerp(ar.pz || 0, br.pz || 0),
          rx: lerp(ar.rx || 0, br.rx || 0),
          ry: lerp(ar.ry || 0, br.ry || 0),
          rz: lerp(ar.rz || 0, br.rz || 0),
          sc: lerp(ar.sc || 1, br.sc || 1),
        },
        idx
      );
      JOINT_ORDER.forEach((name) => {
        const aj = (aSnap.joints && aSnap.joints[name]) || [0, 0, 0];
        const bj = (bSnap.joints && bSnap.joints[name]) || [0, 0, 0];
        this.setJointRotationDeg(
          name,
          lerp(aj[0] || 0, bj[0] || 0),
          lerp(aj[1] || 0, bj[1] || 0),
          lerp(aj[2] || 0, bj[2] || 0),
          idx
        );
      });
    }
    this._updateCrowdAnimation(this.currentTime);
  }

  togglePlay() {
    if (!this.isPlaying) {
      if (this.keyframes.length <= 1) {
        const curSnap = this.exportPoseSnapshot();
        if (this.keyframes.length === 1 && this._posesSignificantlyDifferent(curSnap, this.keyframes[0])) {
          const targetTime = this.currentTime > 0.15 ? this.currentTime : Math.min(this.durationSec, 2.0);
          this.addKeyframe(targetTime);
        }
      }
      if (this.keyframes.length <= 1) {
        this.isPlaying = false;
        this.onStateChange({
          type: "play_hint",
          message: "Move timeline slider (e.g. 2.0s) & pose actor or click Sync → 3D to animate",
        });
        this.onStateChange({ type: "play_changed", isPlaying: false });
        return false;
      }
      if (this.currentTime >= this.durationSec - 0.05) {
        this.seekToTime(0);
      }
      this.isPlaying = true;
    } else {
      this.isPlaying = false;
    }
    this.lastTick = performance.now();
    this.onStateChange({ type: "play_changed", isPlaying: this.isPlaying });
    return this.isPlaying;
  }

  _classifyPoseLabel(snap) {
    const j = (snap && snap.joints) || {};
    const r = (snap && snap.root) || {};
    const lShZ = (j.lShoulder || [0, 0, 0])[2] || 0;
    const rShZ = (j.rShoulder || [0, 0, 0])[2] || 0;
    const lKnee = (j.lKnee || [0, 0, 0])[0] || 0;
    const rKnee = (j.rKnee || [0, 0, 0])[0] || 0;
    const lHip = (j.lHip || [0, 0, 0])[0] || 0;
    const rHip = (j.rHip || [0, 0, 0])[0] || 0;
    const rElX = (j.rElbow || [0, 0, 0])[0] || 0;

    if ((r.py || 0) > 0.4) return "airborne leap";
    if (lHip < -70 && rHip < -70 && lKnee > 70) return "seated pose";
    if (lShZ > 30 && rShZ < -30) return "arms raised overhead";
    if (rElX < -55 && rShZ < -20) return "waving right hand high";
    if (lKnee > 45 || rKnee > 45) return "low crouched ready stance";
    if (Math.abs(lHip - rHip) > 35) return "dynamic running/walking stride";
    if (Math.abs(lShZ) < 12 && Math.abs(rShZ) < 12) return "outstretched T-pose";
    return "balanced standing pose";
  }

  transcribeMotion(characterDesc = "") {
    const total = this.getTotalEntityCount();
    const primaryKind = this.actors[0] ? this.actors[0].kind : "human";
    const kindWord =
      primaryKind === "quadruped" ? "animal" :
      primaryKind === "winged" ? "winged creature" :
      primaryKind === "robot" ? "robot" :
      primaryKind === "vehicle" ? "vehicle" : "character";
    const defaultLabel = total > 1 ? `${total} photorealistic ${kindWord}s` : `A photorealistic ${kindWord}`;
    const actor = (characterDesc || "").trim() || defaultLabel;
    const kfs = this.keyframes.length
      ? [...this.keyframes].sort((a, b) => a.time - b.time)
      : [{ time: 0, ...this.exportPoseSnapshot() }];

    const startSnap = Array.isArray(kfs[0].actors) ? kfs[0].actors[0] : kfs[0];
    const startPose = this._classifyPoseLabel(startSnap);
    if (kfs.length === 1) {
      return `${actor} in a ${startPose}, illuminated by dramatic cinema lighting with subtle natural breathing and rim light`;
    }

    const segments = [];
    for (let i = 0; i < kfs.length - 1; i++) {
      const kfA = kfs[i];
      const kfB = kfs[i + 1];
      const a = Array.isArray(kfA.actors) ? kfA.actors[0] : kfA;
      const b = Array.isArray(kfB.actors) ? kfB.actors[0] : kfB;
      const ar = a.root || {};
      const br = b.root || {};
      const aj = a.joints || {};
      const bj = b.joints || {};
      const actions = [];

      const dx = (br.px || 0) - (ar.px || 0);
      const dy = (br.py || 0) - (ar.py || 0);
      const dz = (br.pz || 0) - (ar.pz || 0);
      const dry = (br.ry || 0) - (ar.ry || 0);

      if (Math.abs(dx) > 0.25) actions.push(dx > 0 ? "moves across frame to the right" : "moves across frame to the left");
      if (Math.abs(dy) > 0.2) actions.push(dy > 0 ? "leaps or rises upward" : "drops into a lower stance");
      if (Math.abs(dz) > 0.25) actions.push(dz > 0 ? "steps forward toward the camera" : "steps back into the scene");
      if (Math.abs(dry) > 15) actions.push(dry > 0 ? "turns body to the right" : "turns body to the left");

      const lShDz = ((bj.lShoulder || [0, 0, 0])[2] || 0) - ((aj.lShoulder || [0, 0, 0])[2] || 0);
      const rShDz = ((bj.rShoulder || [0, 0, 0])[2] || 0) - ((aj.rShoulder || [0, 0, 0])[2] || 0);
      const lElDx = ((bj.lElbow || [0, 0, 0])[0] || 0) - ((aj.lElbow || [0, 0, 0])[0] || 0);
      const rElDx = ((bj.rElbow || [0, 0, 0])[0] || 0) - ((aj.rElbow || [0, 0, 0])[0] || 0);
      const kneeDelta =
        (((bj.lKnee || [0, 0, 0])[0] || 0) - ((aj.lKnee || [0, 0, 0])[0] || 0)) +
        (((bj.rKnee || [0, 0, 0])[0] || 0) - ((aj.rKnee || [0, 0, 0])[0] || 0));
      const hipSwing =
        Math.abs(((bj.lHip || [0, 0, 0])[0] || 0) - ((aj.lHip || [0, 0, 0])[0] || 0)) +
        Math.abs(((bj.rHip || [0, 0, 0])[0] || 0) - ((aj.rHip || [0, 0, 0])[0] || 0));

      if (lShDz > 25 && rShDz < -25) actions.push("raises both arms upward");
      else if (lShDz < -25 && rShDz > 25) actions.push("lowers both arms down");
      else {
        if (Math.abs(lShDz) > 25 || Math.abs(lElDx) > 30) actions.push("moves left arm");
        if (Math.abs(rShDz) > 25 || Math.abs(rElDx) > 30) actions.push(rElDx < -25 ? "raises and waves right hand" : "moves right arm");
      }
      if (hipSwing > 35) actions.push("swings legs forward in an athletic stride");
      else if (kneeDelta > 30) actions.push("bends knees deeper into a crouch");

      const targetLabel = this._classifyPoseLabel(b);
      const phrase = actions.length ? actions.join(", ") : `transitions smoothly into a ${targetLabel}`;
      segments.push(`from ${kfA.time.toFixed(1)}s to ${kfB.time.toFixed(1)}s ${phrase}`);
    }

    return `${actor} starting in a ${startPose}, ${segments.join("; ")}, shot with smooth 24fps cinema camera motion and dramatic rim lighting`;
  }

  _extractColorFromText(text) {
    const t = String(text || "").toLowerCase();
    const palette = [
      [/\b(red|crimson|scarlet)\b/, "#b83a3a"],
      [/\b(blue|navy|cobalt)\b/, "#3d6fa8"],
      [/\b(gold|golden|amber|yellow)\b/, "#c98b2c"],
      [/\b(green|emerald|olive)\b/, "#2f855a"],
      [/\b(black|dark|shadow|obsidian)\b/, "#222834"],
      [/\b(white|silver|chrome|steel|gray|grey)\b/, "#aeb8c7"],
      [/\b(purple|violet)\b/, "#6b46c1"],
      [/\b(orange)\b/, "#c05621"],
    ];
    for (const [re, hex] of palette) {
      if (re.test(t)) return hex;
    }
    return null;
  }

  _detectKindInText(text) {
    const t = String(text || "").toLowerCase();
    // Strip tech/idiom phrases so "AI & Machine Learning", "chatbot", "robotic gibberish" never spawn a 3D robot for human stories
    const cleaned = t
      .replace(/\b(machine\s+learning|chat\s*bot|ai\s+bot|bot\s+replies?|robotic\s+[a-z]+|computer\s+school|software\s+development)\b/g, " ");

    const hasExplicitHumanStory = /\b(client|auntie|uncle|sister|brother|mother|father|mama|papa|braiding|salon|bedroom|apron|hoodie|smiling|laughing|talking|homework|market|crayfish|naira|jollof|chair|laptop|earpiece)\b/.test(cleaned);

    if (/\b(bird|birds|eagle|eagles|hawk|hawks|crow|crows|owl|owls|pigeon|pigeons|seagull|seagulls|dragon|dragons|phoenix|bat|bats|butterfly|butterflies|bee|bees|angel|angels|fairy|fairies|griffin|pegasus|winged|flock|swallow|raven|falcon|pterodactyl)\b/.test(cleaned)) {
      return "winged";
    }
    if (/\b(car|cars|truck|trucks|bus|buses|tank|tanks|ship|ships|spaceship|spaceships|starship|starships|jet|jets|plane|planes|airplane|airplanes|helicopter|helicopters|drone|drones|boat|boats|train|trains|motorcycle|motorcycles|bike|bikes|vehicle|vehicles|ufo|ufos|rocket|rockets|fleet|suv|van|tractor)\b/.test(cleaned)) {
      return "vehicle";
    }
    if (!hasExplicitHumanStory && /\b(robot|robots|mech|mechs|cyborg|cyborgs|android|androids|droid|droids|automaton|transformer|transformers|golem|mecha)\b/.test(cleaned)) {
      return "robot";
    }
    if (/\b(dog|dogs|puppy|puppies|wolf|wolves|cat|cats|kitten|lion|lions|tiger|tigers|bear|bears|horse|horses|pony|deer|elephant|elephants|cow|cows|bull|sheep|goat|fox|foxes|rabbit|rabbits|dinosaur|dinosaurs|trex|beast|beasts|animal|animals|creature|creatures|monster|monsters|pet|pets|herd|pack|panther|cheetah|zebra|giraffe|camel)\b/.test(cleaned)) {
      return "quadruped";
    }
    return "human";
  }

  _extractCountFromText(text) {
    const t = String(text || "").toLowerCase();
    // Strip screenplay ages "(22)", scene/act/shot labels ("scene 1", "scene 2"), alphanumeric codes ("3mtt"),
    // timestamps, aspect ratios, fps, resolutions, years, and currency amounts so they are NEVER parsed as entity counts.
    const cleaned = t
      .replace(/\(\s*\d{1,3}\s*(?:yo|yrs?|years?\s*old)?\s*\)/g, " ")
      .replace(/\b(?:scene|act|shot|part|chapter|episode|ep|page|age|aged|cohort|floor|room|line|year|level|stage|step|version|take)\s*#?\s*\d+\b/g, " ")
      .replace(/\b\d+\s*(?:-|\s)?(?:year|yr)s?[\s-]*old\b/g, " ")
      .replace(/\b\d+[a-z]+\b/g, " ")
      .replace(/\b[a-z]+\d+\b/g, " ")
      .replace(/\b\d+(?:\.\d+)?\s*(?:s|sec|secs|seconds|ms|fps|hz|khz|px|p|k|d|naira|dollars?|usd|ngn|gbp|eur|%|am|pm)\b/g, " ")
      .replace(/\b\d+:\d+\b/g, " ")
      .replace(/\b(?:from|to|at)\s+\d+(?:\.\d+)?\b/g, " ");

    // 1. Explicit digits (2..200)
    const digitMatches = [...cleaned.matchAll(/\b(\d{1,3})\b/g)];
    for (const m of digitMatches) {
      const n = parseInt(m[1], 10);
      if (n >= 2 && n <= 200) {
        return n;
      }
    }

    // 2. Number words (2..200), e.g., "two humans", "a hundred soldiers", "fifty birds", "a dozen robots"
    if (/\b(two\s+hundred)\b/.test(cleaned)) return 200;
    if (/\b(a\s+hundred|one\s+hundred|hundreds?|hundred)\b/.test(cleaned)) return 100;
    const wordNums = [
      [/\b(ninety)\b/, 90],
      [/\b(eighty)\b/, 80],
      [/\b(seventy)\b/, 70],
      [/\b(sixty)\b/, 60],
      [/\b(fifty)\b/, 50],
      [/\b(forty)\b/, 40],
      [/\b(thirty)\b/, 30],
      [/\b(twenty)\b/, 20],
      [/\b(fifteen)\b/, 15],
      [/\b(dozen|twelve)\b/, 12],
      [/\b(ten)\b/, 10],
      [/\b(nine)\b/, 9],
      [/\b(eight)\b/, 8],
      [/\b(seven)\b/, 7],
      [/\b(six)\b/, 6],
      [/\b(five)\b/, 5],
      [/\b(four)\b/, 4],
      [/\b(three|trio)\b/, 3],
      [/\b(two|couple|duo|pair|both|twin|twins)\b/, 2],
    ];
    for (const [re, n] of wordNums) {
      if (re.test(cleaned)) return n;
    }

    // 3. Collective group words
    if (/\b(army|legion|horde|swarm|massive\s+crowd|hundreds|thousands|battalion)\b/.test(cleaned)) return 40;
    if (/\b(crowd|flock|herd|fleet|pack|platoon|mob|audience|multitude)\b/.test(cleaned)) return 16;
    if (/\b(group|squad|team|band|circle\s+of|several|many)\b/.test(cleaned)) return 5;
    if (/\b(each\s+other|shake\s+hands|shaking\s+hands|high\s+five|spar|sparring|duel|versus|vs\.?)\b/.test(cleaned)) return 2;
    return 1;
  }

  _detectEntitiesFromPrompt(text) {
    const full = String(text || "").trim();
    const lower = full.toLowerCase();
    const primaryKind = this._detectKindInText(lower);

    // Check for mixed distinct entities connected by "and", "vs", "over", "chasing", "fighting", "with"
    const parts = lower.split(/\s+(?:and|vs\.?|versus|chasing|fighting|over|with)\s+/i).map((s) => s.trim()).filter(Boolean);
    const detectedKinds = [];
    if (parts.length >= 2 && parts.length <= 4) {
      const partInfos = parts.map((p) => {
        const hasEntityWord = /\b(human|humans|person|people|man|men|woman|women|knight|soldier|warrior|hero|character|child|kid|boy|girl|dancer|fighter|dog|wolf|cat|lion|tiger|bear|horse|animal|creature|monster|dinosaur|bird|eagle|dragon|phoenix|bat|robot|mech|droid|cyborg|car|truck|ship|spaceship|jet|plane|drone|tank|boat|vehicle)\b/.test(p);
        return {
          text: p,
          hasEntityWord,
          kind: this._detectKindInText(p),
          count: this._extractCountFromText(p),
        };
      });
      const validParts = partInfos.filter((p) => p.hasEntityWord);
      if (validParts.length >= 2) {
        const totalMixed = validParts.reduce((acc, p) => acc + p.count, 0);
        if (totalMixed <= 8) {
          validParts.forEach((p) => {
            for (let i = 0; i < p.count; i++) detectedKinds.push(p.kind);
          });
          return {
            totalCount: detectedKinds.length,
            heroKinds: detectedKinds,
            crowdKind: validParts[0].kind,
            extraCrowdCount: 0,
          };
        }
      }
    }

    const totalCount = Math.max(1, Math.min(200, this._extractCountFromText(lower)));
    const heroCount = totalCount > 8 ? 6 : totalCount;
    const extraCrowdCount = Math.max(0, totalCount - heroCount);
    const heroKinds = Array.from({ length: heroCount }, () => primaryKind);

    return {
      totalCount,
      heroKinds,
      crowdKind: primaryKind,
      extraCrowdCount,
    };
  }

  _buildSnapshotFromSpec({ kind = "human", preset = "idle", px = 0, py = 0, pz = 0, rx = 0, ry = 0, rz = 0, sc = 1, joints = {}, color = null }) {
    const safeKind = normalizeEntityKind(kind);
    const key = POSE_ALIASES[preset] || preset;
    const base = safeKind === "human" || safeKind === "robot" ? (POSE_PRESETS[key] || POSE_PRESETS.idle) : {};
    const outJoints = {};
    const clampAngle = (v) => Math.max(-150, Math.min(150, Number(v) || 0));

    // Tailored base poses for non-human rigs
    const nonHumanBase = {};
    if (safeKind === "quadruped") {
      if (key === "sprint" || key === "stride") {
        nonHumanBase.lShoulder = [-38, 0, 0];
        nonHumanBase.rShoulder = [34, 0, 0];
        nonHumanBase.lHip = [36, 0, 0];
        nonHumanBase.rHip = [-34, 0, 0];
        nonHumanBase.head = [-10, 0, 0];
      } else if (key === "crouch" || key === "sit" || key === "kneel") {
        nonHumanBase.pelvis = [12, 0, 0];
        nonHumanBase.lShoulder = [-35, 0, 0];
        nonHumanBase.lElbow = [55, 0, 0];
        nonHumanBase.rShoulder = [-35, 0, 0];
        nonHumanBase.rElbow = [55, 0, 0];
        nonHumanBase.lHip = [-45, 0, 0];
        nonHumanBase.lKnee = [65, 0, 0];
        nonHumanBase.rHip = [-45, 0, 0];
        nonHumanBase.rKnee = [65, 0, 0];
      } else if (key === "cheer" || key === "fly") {
        nonHumanBase.pelvis = [-16, 0, 0];
        nonHumanBase.lShoulder = [-45, 0, 0];
        nonHumanBase.rShoulder = [-45, 0, 0];
        nonHumanBase.lHip = [42, 0, 0];
        nonHumanBase.rHip = [42, 0, 0];
      }
    } else if (safeKind === "winged") {
      if (key === "fly" || key === "cheer" || key === "sprint" || key === "stride") {
        nonHumanBase.lShoulder = [0, 0, 32];
        nonHumanBase.lElbow = [0, 0, 16];
        nonHumanBase.rShoulder = [0, 0, -32];
        nonHumanBase.rElbow = [0, 0, -16];
        nonHumanBase.head = [-12, 0, 0];
      } else if (key === "crouch" || key === "idle") {
        nonHumanBase.lShoulder = [0, 0, -18];
        nonHumanBase.lElbow = [0, 0, -14];
        nonHumanBase.rShoulder = [0, 0, 18];
        nonHumanBase.rElbow = [0, 0, 14];
      }
    }

    JOINT_ORDER.forEach((name) => {
      const b = nonHumanBase[name] || base[name] || [0, 0, 0];
      const o = joints[name];
      if (Array.isArray(o)) {
        outJoints[name] = [clampAngle(o[0]), clampAngle(o[1]), clampAngle(o[2])];
      } else if (typeof o === "number" && Number.isFinite(o)) {
        if (name === "lShoulder" || name === "rShoulder") {
          outJoints[name] = [b[0], b[1], clampAngle(o)];
        } else if (name === "head" || name === "neck") {
          outJoints[name] = [b[0], clampAngle(o), b[2]];
        } else {
          outJoints[name] = [clampAngle(o), b[1], b[2]];
        }
      } else if (o && typeof o === "object") {
        outJoints[name] = [clampAngle(o.rx ?? o.x ?? b[0]), clampAngle(o.ry ?? o.y ?? b[1]), clampAngle(o.rz ?? o.z ?? b[2])];
      } else {
        outJoints[name] = [b[0], b[1], b[2]];
      }
    });
    const clamp = (v, lo, hi) => Math.max(lo, Math.min(hi, Number(v) || 0));
    return {
      kind: safeKind,
      root: {
        px: Number(clamp(px, -8.0, 8.0).toFixed(2)),
        py: Number(clamp(py, -0.5, 4.0).toFixed(2)),
        pz: Number(clamp(pz, -8.0, 8.0).toFixed(2)),
        rx: Math.round(clamp(rx, -180, 180)),
        ry: Math.round(clamp(ry, -180, 180)),
        rz: Math.round(clamp(rz, -180, 180)),
        sc: Number(Math.max(0.4, Math.min(2.2, Number(sc) || 1)).toFixed(2)),
      },
      joints: outJoints,
      color: color || ACTOR_COLORS[0],
    };
  }

  _parsePromptToChoreography(promptText, characterText = "") {
    const full = `${characterText} ${promptText}`.trim();
    const lower = full.toLowerCase();
    const chosenColor = this._extractColorFromText(full);
    const detected = this._detectEntitiesFromPrompt(full);
    const heroCount = detected.heroKinds.length;

    const rawClauses = String(promptText || "")
      .split(/\s*(?:,|;|\.| then | and then | next | after that | while )\s*/i)
      .map((s) => s.trim())
      .filter(Boolean);
    const clauses = rawClauses.length ? rawClauses : [promptText || "idle"];

    const actorTracks = Array.from({ length: heroCount }, (_, aIdx) => ({
      kind: detected.heroKinds[aIdx] || "human",
      color: aIdx === 0 && chosenColor ? chosenColor : ACTOR_COLORS[aIdx % ACTOR_COLORS.length],
      keyframes: [],
    }));

    const isCircle = /\b(circle|ring|around)\b/.test(lower);
    const baseSpacing = heroCount > 1 ? Math.min(1.25, 3.8 / heroCount) : 0;

    const getBasePos = (aIdx) => {
      const k = actorTracks[aIdx].kind;
      const spreadMul = k === "vehicle" || k === "winged" ? 1.85 : 1.45;
      if (heroCount === 1) return { x: 0, z: 0, ry: 0 };
      if (isCircle && heroCount >= 3) {
        const ang = (aIdx / heroCount) * Math.PI * 2;
        const rad = k === "vehicle" ? 2.1 : 1.35;
        return { x: Math.sin(ang) * rad, z: Math.cos(ang) * rad, ry: Math.round(-ang * RAD + 180) };
      }
      const x = (aIdx - (heroCount - 1) / 2) * baseSpacing * spreadMul;
      const z = aIdx % 2 === 1 ? -0.45 : 0.25;
      const ry = heroCount === 2 ? (aIdx === 0 ? 48 : -48) : x < 0 ? 18 : x > 0 ? -18 : 0;
      return { x, z, ry };
    };

    let curCenterShiftX = lower.includes("from the left") || lower.includes("on the left") ? -1.2 : 0;
    let curCenterShiftZ = 0;
    let crowdAction = "idle";

    for (let i = 0; i < clauses.length; i++) {
      const c = clauses[i].toLowerCase();
      if (/\bleft\b/.test(c) && /\b(move|walk|run|stride|march|go|step|drive|fly|race)\b/.test(c) && !/\bleft arm\b|\bleft hand\b|\blook left\b/.test(c)) {
        curCenterShiftX = c.includes("from the left") ? -1.2 : Math.max(-2.0, curCenterShiftX - 1.0);
        crowdAction = "left";
      } else if (/\bright\b/.test(c) && /\b(move|walk|run|stride|march|go|step|drive|fly|race)\b/.test(c) && !/\bright arm\b|\bright hand\b|\blook right\b/.test(c)) {
        curCenterShiftX = Math.min(2.0, curCenterShiftX + 1.1);
        crowdAction = "right";
      }
      if (/\b(forward|closer|camera|charge|charging|attack|march|marching)\b/.test(c)) curCenterShiftZ = Math.min(1.6, curCenterShiftZ + 0.75);
      else if (/\b(back|retreat|away)\b/.test(c)) curCenterShiftZ = Math.max(-1.6, curCenterShiftZ - 0.75);

      const isFight = /\b(fight|fighting|punch|kick|spar|battle|duel|box|attack|charge)\b/.test(c);
      const isFly = /\b(fly|flying|soar|soaring|hover|glide|swoop)\b/.test(c);
      const isJump = /\b(jump|leap|hop|rise)\b/.test(c);
      const isFlip = /\b(flip|backflip|somersault|spin)\b/.test(c);
      const isHandshake = /\b(shake\s+hands|handshake|greet|hug|meet)\b/.test(c);
      const isType = /\b(type|typing|laptop|computer|coding|code|keyboard|desk|tutorial|software|chatbot)\b/.test(c);
      const isWork = /\b(braid|braiding|salon|bagging|crayfish|cook|cooking|work|working|comb|hair|serving|hands|tweak|writing|notes)\b/.test(c);
      const isPhone = /\b(phone|screen|email|notification|texting|earpiece|call|calling|reading|stares)\b/.test(c);
      const isCarry = /\b(plate|tray|jollof|carrying|carry|brings|holding)\b/.test(c);
      const isTalk = /\b(talk|talking|speak|speaking|say|says|ask|asking|smile|smiling|laugh|laughing|reply|replies|haggle|shouts|sorry|auntie|client)\b/.test(c);
      const isSit = /\b(sit|sitting|seated|chair)\b/.test(c);
      const isKneel = /\b(kneel|kneeling)\b/.test(c);
      const isCrouch = /\b(crouch|duck|squat|low|sneak|stalk)\b/.test(c);
      const isKick = /\b(kick|high kick)\b/.test(c);
      const isPunch = /\b(punch|strike|hit)\b/.test(c);
      const isWave = /\b(wave|waving|hello)\b/.test(c);
      const isCheer = /\b(cheer|both arms|hands up|raise|victory|arms up)\b/.test(c);
      const isDance = /\b(dance|dancing|boogie|groove)\b/.test(c);
      const isBow = /\b(bow|salute|nod)\b/.test(c);
      const isRun = /\b(run|running|sprint|jog|gallop|race|racing|drive|driving|speed)\b/.test(c);
      const isWalk = /\b(walk|walking|stride|march|marching|step|prowl)\b/.test(c);

      if (isFly) crowdAction = "fly";
      else if (isJump || isCheer) crowdAction = "jump";
      else if (isDance) crowdAction = "dance";
      else if (isRun || isFight) crowdAction = "charge";
      else if (isWalk) crowdAction = "march";

      for (let aIdx = 0; aIdx < heroCount; aIdx++) {
        const kind = actorTracks[aIdx].kind;
        const bp = getBasePos(aIdx);
        const px = bp.x + curCenterShiftX;
        const pz = bp.z + curCenterShiftZ;
        const ry = isRun || isWalk ? (curCenterShiftX >= 0 ? 64 : -64) : bp.ry;

        if (kind === "winged") {
          const baseY = isFly || isJump ? 1.15 : 0.35;
          actorTracks[aIdx].keyframes.push({
            preset: "fly",
            px,
            py: baseY,
            pz,
            rx: 8,
            ry,
            rz: 0,
            joints: { lShoulder: [0, 0, 40], lElbow: [0, 0, 22], rShoulder: [0, 0, -40], rElbow: [0, 0, -22] },
          });
          actorTracks[aIdx].keyframes.push({
            preset: "fly",
            px: px + (aIdx % 2 === 0 ? 0.35 : -0.35),
            py: baseY + 0.45,
            pz: pz + 0.5,
            rx: -6,
            ry,
            rz: aIdx % 2 === 0 ? 8 : -8,
            joints: { lShoulder: [0, 0, -34], lElbow: [0, 0, -18], rShoulder: [0, 0, 34], rElbow: [0, 0, 18] },
          });
        } else if (kind === "vehicle") {
          const driveY = isFly ? 1.1 : 0;
          actorTracks[aIdx].keyframes.push({ preset: "idle", px: px - 0.5, py: driveY, pz, rx: 0, ry: isRun || isWalk ? 72 : ry, rz: 0, joints: {} });
          actorTracks[aIdx].keyframes.push({
            preset: "idle",
            px: px + 0.9,
            py: driveY,
            pz: pz + 0.45,
            rx: isRun ? -4 : 0,
            ry: isRun || isWalk ? 72 : ry,
            rz: 0,
            joints: { lShoulder: [120, 0, 0], rShoulder: [120, 0, 0], lHip: [120, 0, 0], rHip: [120, 0, 0] },
          });
        } else if (kind === "quadruped") {
          if (isJump) {
            actorTracks[aIdx].keyframes.push({ preset: "crouch", px, py: 0, pz, rx: 0, ry, rz: 0, joints: {} });
            actorTracks[aIdx].keyframes.push({ preset: "cheer", px, py: 0.78, pz: pz + 0.35, rx: -14, ry, rz: 0, joints: {} });
            actorTracks[aIdx].keyframes.push({ preset: "idle", px, py: 0, pz: pz + 0.6, rx: 0, ry, rz: 0, joints: {} });
          } else if (isRun || isWalk || isFight) {
            actorTracks[aIdx].keyframes.push({ preset: "sprint", px: px - 0.4, py: 0, pz, rx: 0, ry, rz: 0, joints: {} });
            actorTracks[aIdx].keyframes.push({
              preset: "stride",
              px: px + 0.85,
              py: 0.14,
              pz: pz + 0.35,
              rx: 0,
              ry,
              rz: 0,
              joints: { lShoulder: [36, 0, 0], rShoulder: [-38, 0, 0], lHip: [-36, 0, 0], rHip: [36, 0, 0] },
            });
          } else {
            const p = isSit || isCrouch || isKneel ? "crouch" : "idle";
            actorTracks[aIdx].keyframes.push({ preset: p, px, py: 0, pz, rx: 0, ry, rz: 0, joints: {} });
          }
        } else if (isFlip) {
          actorTracks[aIdx].keyframes.push({ preset: "crouch", px, py: 0, pz, rx: 0, ry, rz: 0, joints: {} });
          actorTracks[aIdx].keyframes.push({ preset: "backflip", px, py: 1.05, pz, rx: -145, ry, rz: 0, joints: {} });
          actorTracks[aIdx].keyframes.push({ preset: "idle", px, py: 0, pz, rx: 0, ry, rz: 0, joints: {} });
        } else if (isJump) {
          actorTracks[aIdx].keyframes.push({ preset: "crouch", px, py: 0, pz, rx: 0, ry, rz: 0, joints: {} });
          actorTracks[aIdx].keyframes.push({
            preset: "cheer",
            px,
            py: aIdx % 2 === 0 ? 0.9 : 0.72,
            pz,
            rx: 0,
            ry,
            rz: 0,
            joints: { lKnee: [42, 0, 0], rKnee: [44, 0, 0] },
          });
          actorTracks[aIdx].keyframes.push({ preset: "idle", px, py: 0, pz, rx: 0, ry, rz: 0, joints: {} });
        } else if (isFight) {
          const facing = aIdx % 2 === 0 ? 82 : -82;
          const xOff = heroCount === 2 ? (aIdx === 0 ? -0.68 : 0.68) : px;
          actorTracks[aIdx].keyframes.push({
            preset: aIdx % 2 === 0 ? "punch" : "guard",
            px: xOff,
            py: 0,
            pz,
            rx: 0,
            ry: facing,
            rz: 0,
            joints: {},
          });
          actorTracks[aIdx].keyframes.push({
            preset: aIdx % 2 === 0 ? "guard" : isKick ? "kick" : "punch",
            px: xOff * 0.85,
            py: 0,
            pz,
            rx: 0,
            ry: facing,
            rz: 0,
            joints: {},
          });
        } else if (isHandshake) {
          const facing = aIdx % 2 === 0 ? 78 : -78;
          const xOff = heroCount === 2 ? (aIdx === 0 ? -0.56 : 0.56) : px * 0.75;
          actorTracks[aIdx].keyframes.push({
            preset: "idle",
            px: xOff,
            py: 0,
            pz,
            rx: 0,
            ry: facing,
            rz: 0,
            joints: { rShoulder: [-56, -8, 10], rElbow: [-24, 0, 0] },
          });
        } else {
          let preset = "idle";
          const joints = {};
          if (isType) preset = "type";
          else if (isPhone) preset = "phone";
          else if (isCarry) preset = "carry";
          else if (isWork) preset = aIdx === 0 ? "work" : "sit";
          else if (isTalk) preset = "talk";
          else if (isSit) preset = "sit";
          else if (isKneel) preset = "kneel";
          else if (isCrouch) preset = "crouch";
          else if (isKick) preset = "kick";
          else if (isPunch) preset = "punch";
          else if (isWave) preset = "wave";
          else if (isCheer) preset = "cheer";
          else if (isDance) preset = aIdx % 2 === 0 ? "dance" : "talk";
          else if (isBow) preset = "bow";
          else if (isRun) preset = "sprint";
          else if (isWalk) preset = "stride";
          else if (isFly) preset = "fly";
          else if (/\btpose|t-pose\b/.test(c)) preset = "tpose";

          const py = isFly ? 0.85 : 0;
          actorTracks[aIdx].keyframes.push({ preset, px, py, pz, rx: 0, ry, rz: 0, joints });
        }
      }
    }

    actorTracks.forEach((track, aIdx) => {
      if (track.keyframes.length === 1) {
        const only = track.keyframes[0];
        if (only.preset === "sprint" || only.preset === "stride") {
          const endX = Math.min(2.6, Math.max(-2.6, only.px + (only.ry >= 0 ? 1.4 : -1.4)));
          track.keyframes.push({
            ...only,
            px: endX,
            joints: { lShoulder: [36, -10, -56], rShoulder: [-38, 10, 56], lHip: [-34, 0, -4], rHip: [34, 0, 4] },
          });
        } else if (only.preset === "wave") {
          track.keyframes.push({ ...only, joints: { rElbow: [-98, 0, -16], rWrist: [0, 0, -24] } });
          track.keyframes.push({ ...only });
        } else if (only.preset === "dance") {
          track.keyframes.push({ ...only, preset: "cheer", ry: (only.ry || 0) + 45 });
          track.keyframes.push({ ...only, ry: (only.ry || 0) - 25 });
        } else {
          track.keyframes.push({
            ...only,
            ry: (only.ry || 0) + (aIdx % 2 === 0 ? 18 : -18),
            joints: { ...only.joints, head: [-6, aIdx % 2 === 0 ? 20 : -20, 4] },
          });
        }
      }
      track.keyframes = track.keyframes.map((k, idx) => ({
        t_frac: idx / Math.max(1, track.keyframes.length - 1),
        ...k,
      }));
    });

    const crowd =
      detected.extraCrowdCount > 0
        ? {
            extraCount: detected.extraCrowdCount,
            kind: detected.crowdKind,
            formation: isCircle ? "circle" : detected.crowdKind === "winged" ? "flock" : "grid",
            action: crowdAction,
            color: chosenColor || ACTOR_COLORS[0],
          }
        : null;

    return { actors: actorTracks, crowd, totalCount: detected.totalCount };
  }

  syncFromPrompt(promptText, characterText = "", aiPlan = null) {
    const localPlan = this._parsePromptToChoreography(promptText, characterText);
    let actorTracks = localPlan.actors;
    let crowdCfg = localPlan.crowd;

    if (aiPlan && Array.isArray(aiPlan.actors) && aiPlan.actors.length > 0) {
      // Never let an AI plan shrink the user's requested hero count or erase a requested crowd
      if (aiPlan.actors.length >= localPlan.actors.length) {
        actorTracks = aiPlan.actors.map((t, idx) => ({
          ...t,
          kind: normalizeEntityKind(t.kind || (localPlan.actors[idx] && localPlan.actors[idx].kind) || "human"),
        }));
      }
      if (aiPlan.crowd && Number(aiPlan.crowd.count) > actorTracks.length) {
        const aiTotal = Math.min(200, Math.floor(Number(aiPlan.crowd.count)));
        const wantExtra = Math.max(localPlan.crowd ? localPlan.crowd.extraCount : 0, aiTotal - actorTracks.length);
        crowdCfg = {
          extraCount: wantExtra,
          kind: normalizeEntityKind(aiPlan.crowd.kind || (localPlan.crowd && localPlan.crowd.kind) || actorTracks[0].kind),
          formation: aiPlan.crowd.formation || (localPlan.crowd && localPlan.crowd.formation) || "grid",
          action: aiPlan.crowd.action || (localPlan.crowd && localPlan.crowd.action) || "march",
          color: aiPlan.crowd.color || (localPlan.crowd && localPlan.crowd.color) || ACTOR_COLORS[0],
        };
      }
    } else if (aiPlan && Array.isArray(aiPlan.keyframes) && aiPlan.keyframes.length >= 2 && localPlan.actors.length === 1) {
      actorTracks = [{ kind: aiPlan.kind || localPlan.actors[0].kind, color: aiPlan.color || null, keyframes: aiPlan.keyframes }];
    }

    const fallbackColor = this._extractColorFromText(`${characterText} ${promptText}`);
    const nActors = Math.max(1, Math.min(12, actorTracks.length));
    const specs = actorTracks.slice(0, nActors).map((t, aIdx) => ({
      kind: normalizeEntityKind(t.kind || "human"),
      color:
        (t.color && /^#[0-9a-f]{6}$/i.test(String(t.color)) ? t.color : null) ||
        (aIdx === 0 && fallbackColor ? fallbackColor : ACTOR_COLORS[aIdx % ACTOR_COLORS.length]),
    }));

    this.ensureActorSpecs(specs, false);
    if (crowdCfg && crowdCfg.extraCount > 0) {
      this.setCrowdConfig(crowdCfg);
    } else {
      this.clearCrowd();
    }

    // Collect unified sorted normalized timestamps across all actors
    const fracSet = new Set([0, 1]);
    actorTracks.slice(0, nActors).forEach((t) => {
      (t.keyframes || []).forEach((k, idx, arr) => {
        const f = typeof k.t_frac === "number" ? Math.max(0, Math.min(1, k.t_frac)) : idx / Math.max(1, arr.length - 1);
        fracSet.add(Number(f.toFixed(3)));
      });
    });
    const fracs = Array.from(fracSet).sort((a, b) => a - b);

    const resolveTrackAtFrac = (track, f, aIdx) => {
      const list = (track.keyframes || [])
        .map((k, idx, arr) => ({
          ...k,
          _f: typeof k.t_frac === "number" ? Math.max(0, Math.min(1, k.t_frac)) : idx / Math.max(1, arr.length - 1),
        }))
        .sort((a, b) => a._f - b._f);
      if (!list.length) return { preset: "idle", px: aIdx * 0.8, py: 0, pz: 0, ry: 0 };
      let best = list[0];
      for (const item of list) {
        if (Math.abs(item._f - f) <= 0.001) return item;
        if (item._f <= f) best = item;
      }
      return best;
    };

    this.keyframes = fracs.map((f) => {
      const time = Number((f * this.durationSec).toFixed(2));
      const actorSnaps = [];
      for (let aIdx = 0; aIdx < nActors; aIdx++) {
        const track = actorTracks[aIdx] || {};
        const kf = resolveTrackAtFrac(track, f, aIdx);
        actorSnaps.push(
          this._buildSnapshotFromSpec({
            kind: specs[aIdx].kind,
            preset: kf.preset || "idle",
            px: kf.px ?? 0,
            py: kf.py ?? 0,
            pz: kf.pz ?? 0,
            rx: kf.rx ?? 0,
            ry: kf.ry ?? 0,
            rz: kf.rz ?? 0,
            sc: kf.sc ?? 1,
            joints: kf.joints || {},
            color: specs[aIdx].color,
          })
        );
      }
      return {
        time,
        ...actorSnaps[0],
        actors: actorSnaps,
        crowd: this.crowdConfig ? { ...this.crowdConfig } : null,
      };
    });

    if (this.getTotalEntityCount() > 4) {
      this.resetCamera();
    }

    this.seekToTime(0);
    this.isPlaying = this.keyframes.length > 1;
    this.lastTick = performance.now();
    this.onStateChange({ type: "actors_changed", count: this.actors.length, totalCount: this.getTotalEntityCount(), selected: this.selectedActorIdx });
    this.onStateChange({ type: "keyframes_changed", skipTranscribe: true });
    this.onStateChange({ type: "time_tick", time: this.currentTime });
    this.onStateChange({ type: "play_changed", isPlaying: this.isPlaying });
    return this.keyframes.length;
  }

  captureStillPng() {
    const prevShow = this.showJointDotsFlag;
    this.setShowJoints(false);
    this.renderer.render(this.scene, this.camera);
    const dataUrl = this.renderer.domElement.toDataURL("image/png");
    this.setShowJoints(prevShow);
    return dataUrl;
  }

  captureAnimationFrames(numFrames = 8) {
    const prevTime = this.currentTime;
    const prevPlaying = this.isPlaying;
    const prevShow = this.showJointDotsFlag;
    this.isPlaying = false;
    this.setShowJoints(false);

    const frames = [];
    const count = this.keyframes.length > 1 ? Math.max(4, numFrames) : 1;
    for (let i = 0; i < count; i++) {
      if (count > 1) {
        const t = (i / (count - 1)) * this.durationSec;
        this.seekToTime(t);
      }
      this.renderer.render(this.scene, this.camera);
      frames.push(this.renderer.domElement.toDataURL("image/png"));
    }

    this.setShowJoints(prevShow);
    this.seekToTime(prevTime);
    this.isPlaying = prevPlaying;
    return frames;
  }

  exportScenePayload() {
    return {
      rig: this.exportPoseSnapshot(),
      keyframes: this.keyframes,
      camera: {
        spherical: this.camSpherical,
        target: [this.camTarget.x, this.camTarget.y, this.camTarget.z],
      },
    };
  }

  loadScenePayload(sceneRow) {
    try {
      const rig = JSON.parse(sceneRow.rig_json || "{}");
      const kfs = JSON.parse(sceneRow.keyframes_json || "[]");
      const cam = JSON.parse(sceneRow.camera_json || "{}");
      this.keyframes = Array.isArray(kfs) ? kfs : [];
      if (cam.spherical) this.camSpherical = cam.spherical;
      if (Array.isArray(cam.target)) this.camTarget.set(...cam.target);
      this._updateCamera();
      this.applyPoseSnapshot(rig);
      this.onStateChange({ type: "keyframes_changed" });
    } catch (e) {
      console.error("Failed loading scene", e);
    }
  }

  getJointOptions() {
    return JOINT_ORDER.map((id) => ({ id, label: JOINT_LABELS[id] || id }));
  }

  resize() {
    if (!this.container) return;
    const w = Math.max(200, this.container.clientWidth);
    const h = Math.max(180, this.container.clientHeight);
    this.camera.aspect = w / h;
    this.camera.updateProjectionMatrix();
    this.renderer.setSize(w, h);
  }

  _pullLimbByDrag(jointTag, dx, dy) {
    // Move the dragged limb naturally in screen space by bending its kinematic chain
    const moveArm = (side) => {
      const sign = side === "l" ? -1 : 1;
      const sh = this.joints[`${side}Shoulder`];
      const el = this.joints[`${side}Elbow`];
      if (!sh || !el) return;
      sh.rotation.z = Math.max(-2.6, Math.min(2.6, sh.rotation.z + dy * -0.012 * sign));
      sh.rotation.y = Math.max(-2.2, Math.min(2.2, sh.rotation.y + dx * 0.012));
      if (jointTag.endsWith("Wrist") || jointTag.endsWith("Elbow")) {
        el.rotation.x = Math.max(-2.5, Math.min(0.4, el.rotation.x + dy * 0.014));
        el.rotation.z = Math.max(-2.2, Math.min(2.2, el.rotation.z + dx * 0.01));
      }
    };
    const moveLeg = (side) => {
      const hip = this.joints[`${side}Hip`];
      const knee = this.joints[`${side}Knee`];
      if (!hip || !knee) return;
      hip.rotation.x = Math.max(-2.4, Math.min(1.6, hip.rotation.x + dy * 0.012));
      hip.rotation.z = Math.max(-1.4, Math.min(1.4, hip.rotation.z + dx * 0.01));
      if (jointTag.endsWith("Ankle") || jointTag.endsWith("Knee")) {
        knee.rotation.x = Math.max(0, Math.min(2.5, knee.rotation.x - dy * 0.014));
      }
    };

    if (jointTag.startsWith("lShoulder") || jointTag.startsWith("lElbow") || jointTag.startsWith("lWrist")) {
      moveArm("l");
    } else if (jointTag.startsWith("rShoulder") || jointTag.startsWith("rElbow") || jointTag.startsWith("rWrist")) {
      moveArm("r");
    } else if (jointTag.startsWith("lHip") || jointTag.startsWith("lKnee") || jointTag.startsWith("lAnkle")) {
      moveLeg("l");
    } else if (jointTag.startsWith("rHip") || jointTag.startsWith("rKnee") || jointTag.startsWith("rAnkle")) {
      moveLeg("r");
    } else if (jointTag === "head" || jointTag === "neck") {
      const h = this.joints.head;
      const sp = this.joints.spine;
      if (h) {
        h.rotation.y = Math.max(-1.6, Math.min(1.6, h.rotation.y + dx * 0.015));
        h.rotation.x = Math.max(-1.2, Math.min(1.2, h.rotation.x + dy * 0.015));
      }
      if (sp) {
        sp.rotation.z = Math.max(-1.0, Math.min(1.0, sp.rotation.z - dx * 0.006));
        sp.rotation.x = Math.max(-1.0, Math.min(1.4, sp.rotation.x + dy * 0.006));
      }
    } else {
      const ch = this.joints[jointTag] || this.joints.spine;
      if (ch) {
        ch.rotation.y += dx * 0.014;
        ch.rotation.x += dy * 0.014;
      }
    }
  }

  _bindEvents() {
    const dom = this.renderer.domElement;
    let dragMode = null; // 'orbit' | 'pan' | 'pose' | 'limb' | 'actor'
    let draggedLimb = "head";
    let shiftHeld = false;
    let lastX = 0;
    let lastY = 0;

    dom.addEventListener("contextmenu", (e) => e.preventDefault());

    dom.addEventListener("pointerdown", (e) => {
      lastX = e.clientX;
      lastY = e.clientY;
      shiftHeld = e.shiftKey;
      dom.setPointerCapture(e.pointerId);

      if (e.button === 2 || e.altKey) {
        dragMode = e.shiftKey ? "pan" : "orbit";
        return;
      }

      const rect = dom.getBoundingClientRect();
      this.pointer.x = ((e.clientX - rect.left) / rect.width) * 2 - 1;
      this.pointer.y = -((e.clientY - rect.top) / rect.height) * 2 + 1;
      this.raycaster.setFromCamera(this.pointer, this.camera);

      // 1. Check joint dots of selected actor first
      const dotHits = this.raycaster.intersectObjects(Object.values(this.jointDots), false);
      if (dotHits.length > 0) {
        const jName = dotHits[0].object.userData.jointName;
        this.selectJoint(jName);
        if (this.stageMode === "move" && jName !== "pelvis") {
          dragMode = "limb";
          draggedLimb = jName;
        } else if (this.stageMode === "move") {
          dragMode = "actor";
        } else {
          dragMode = "pose";
        }
        return;
      }

      // 2. Check body meshes across ALL actors so user can click any person & drag any limb directly
      const allMeshes = this.actors.flatMap((a) => a.hitMeshes);
      const bodyHits = this.raycaster.intersectObjects(allMeshes, false);
      if (bodyHits.length > 0) {
        const hitObj = bodyHits[0].object;
        const aIdx = Math.max(0, this.actors.indexOf(hitObj.userData.rigRef));
        const jName = hitObj.userData.jointName || "spine";
        if (aIdx !== this.selectedActorIdx) {
          this.selectActor(aIdx, true);
        }
        this.selectJoint(jName);

        if (this.stageMode === "move") {
          if (jName === "pelvis" || jName === "spine" || e.shiftKey) {
            dragMode = "actor";
          } else {
            dragMode = "limb";
            draggedLimb = jName;
          }
        } else if (this.stageMode === "pose") {
          dragMode = e.shiftKey ? "limb" : "pose";
          draggedLimb = jName;
        } else {
          dragMode = "actor";
        }
        return;
      }

      // 3. Empty stage background click
      if (this.stageMode !== "pose") {
        dragMode = "actor";
      } else {
        dragMode = "orbit";
      }
    });

    dom.addEventListener("pointermove", (e) => {
      if (!dragMode) return;
      const dx = e.clientX - lastX;
      const dy = e.clientY - lastY;
      lastX = e.clientX;
      lastY = e.clientY;
      shiftHeld = e.shiftKey;

      if (dragMode === "orbit") {
        this.camSpherical.theta -= dx * 0.008;
        this.camSpherical.phi = Math.max(0.25, Math.min(Math.PI * 0.48, this.camSpherical.phi - dy * 0.008));
        this._updateCamera();
      } else if (dragMode === "pan") {
        this.camTarget.x -= dx * 0.006;
        this.camTarget.y += dy * 0.006;
        this._updateCamera();
      } else if (dragMode === "pose") {
        const j = this.joints[this.selectedJoint];
        if (j) {
          j.rotation.z += dx * 0.015;
          j.rotation.x += dy * 0.015;
          this.onStateChange({ type: "pose_changed" });
        }
      } else if (dragMode === "limb") {
        this._pullLimbByDrag(draggedLimb, dx, dy);
        this.onStateChange({ type: "pose_changed" });
      } else if (dragMode === "actor") {
        if (this.stageMode === "move") {
          this.actorRoot.position.x += dx * 0.012;
          if (shiftHeld) {
            this.actorRoot.position.y = Math.max(-0.5, Math.min(2.5, this.actorRoot.position.y - dy * 0.012));
          } else {
            this.actorRoot.position.z += dy * 0.012;
          }
        } else if (this.stageMode === "rotate") {
          this.actorRoot.rotation.y += dx * 0.015;
          this.actorRoot.rotation.x = Math.max(-Math.PI, Math.min(Math.PI, this.actorRoot.rotation.x + dy * 0.012));
        } else if (this.stageMode === "scale") {
          const s = Math.max(0.5, Math.min(1.8, this.actorRoot.scale.x + -dy * 0.006));
          this.actorRoot.scale.setScalar(s);
        }
        this.onStateChange({ type: "pose_changed" });
      }
    });

    const endDrag = () => {
      const wasPoseOrActor = dragMode === "pose" || dragMode === "limb" || dragMode === "actor";
      dragMode = null;
      if (wasPoseOrActor) {
        this.recordAutoKeyframeIfEnabled();
      }
    };
    dom.addEventListener("pointerup", endDrag);
    dom.addEventListener("pointercancel", endDrag);

    dom.addEventListener(
      "wheel",
      (e) => {
        e.preventDefault();
        this.camSpherical.radius = Math.max(2.0, Math.min(24.0, this.camSpherical.radius + e.deltaY * 0.005));
        this._updateCamera();
      },
      { passive: false }
    );

    window.addEventListener("resize", () => this.resize());
  }

  _animate() {
    requestAnimationFrame(() => this._animate());
    const now = performance.now();
    const dt = Math.min(0.1, (now - this.lastTick) / 1000);
    this.lastTick = now;

    if (this.isPlaying && this.keyframes.length > 1) {
      let nextT = this.currentTime + dt;
      if (nextT >= this.durationSec) {
        this.onStateChange({ type: "play_cycle_end" });
        if (this.loopPlayback) {
          nextT = 0;
          this.seekToTime(nextT);
          this.onStateChange({ type: "time_tick", time: this.currentTime });
        } else {
          this.seekToTime(this.durationSec);
          this.isPlaying = false;
          this.onStateChange({ type: "time_tick", time: this.currentTime });
          this.onStateChange({ type: "play_changed", isPlaying: false });
        }
      } else {
        this.seekToTime(nextT);
        this.onStateChange({ type: "time_tick", time: this.currentTime });
      }
    }

    this.renderer.render(this.scene, this.camera);
  }
}
