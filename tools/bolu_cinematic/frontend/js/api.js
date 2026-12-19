/**
 * Typed REST client for Bolu Cinematic Studio local backend.
 */

async function request(path, options = {}) {
  const res = await fetch(path, {
    headers: { "Content-Type": "application/json", ...(options.headers || {}) },
    ...options,
  });
  const data = await res.json().catch(() => ({}));
  if (!res.ok) {
    throw new Error(data.error || `HTTP ${res.status}`);
  }
  return data;
}

export const api = {
  health: () => request("/api/health"),
  listProjects: () => request("/api/projects"),
  createProject: (payload) =>
    request("/api/projects", { method: "POST", body: JSON.stringify(payload) }),
  deleteProject: (projectId) => request(`/api/projects/${projectId}`, { method: "DELETE" }),
  listScenes: (projectId) => request(`/api/scenes?project_id=${projectId}`),
  saveScene: (payload) =>
    request("/api/scenes", { method: "POST", body: JSON.stringify(payload) }),
  listSketches: (projectId) => request(`/api/sketches?project_id=${projectId}`),
  saveSketch: (payload) =>
    request("/api/sketches", { method: "POST", body: JSON.stringify(payload) }),
  listVoices: (projectId) => request(`/api/voices?project_id=${projectId}`),
  synthesizeVoice: (payload) =>
    request("/api/voices/synthesize", { method: "POST", body: JSON.stringify(payload) }),
  uploadVoice: (payload) =>
    request("/api/voices/upload", { method: "POST", body: JSON.stringify(payload) }),
  deleteVoice: (voiceId) => request(`/api/voices/${voiceId}`, { method: "DELETE" }),
  listJobs: (projectId) => request(`/api/jobs?project_id=${projectId}`),
  getJob: (jobId) => request(`/api/jobs/${jobId}`),
  generateVideo: (payload) =>
    request("/api/jobs/generate", { method: "POST", body: JSON.stringify(payload) }),
  deleteJob: (jobId) => request(`/api/jobs/${jobId}`, { method: "DELETE" }),
  listModels: () => request("/api/models"),
  choreograph: (payload) =>
    request("/api/stage/choreograph", { method: "POST", body: JSON.stringify(payload) }),
  getSettings: () => request("/api/settings"),
  updateSettings: (payload) =>
    request("/api/settings", { method: "PUT", body: JSON.stringify(payload) }),
};
