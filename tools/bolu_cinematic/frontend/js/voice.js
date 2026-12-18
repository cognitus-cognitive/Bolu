/**
 * Sunny 24 kHz Voice Synthesis + Microphone Recorder Controller.
 */

import { api } from "./api.js";

export class VoiceController {
  constructor(onVoicesChanged) {
    this.onVoicesChanged = onVoicesChanged || (() => {});
    this.mediaRecorder = null;
    this.chunks = [];
    this.stream = null;
  }

  async synthesizeSunny({ projectId, name, text, voiceProfile }) {
    const res = await api.synthesizeVoice({
      project_id: projectId,
      name,
      text,
      voice_profile: voiceProfile,
    });
    await this.onVoicesChanged(res.voice);
    return res;
  }

  async startRecording(onStatus) {
    if (!navigator.mediaDevices || !navigator.mediaDevices.getUserMedia) {
      throw new Error("Microphone recording requires HTTPS or localhost in this browser.");
    }
    this.stream = await navigator.mediaDevices.getUserMedia({ audio: true });
    this.chunks = [];
    this.mediaRecorder = new MediaRecorder(this.stream);
    this.mediaRecorder.ondataavailable = (e) => {
      if (e.data && e.data.size > 0) this.chunks.push(e.data);
    };
    this.mediaRecorder.start();
    onStatus("Recording microphone...");
  }

  stopAndUpload({ projectId, name, onStatus }) {
    return new Promise((resolve, reject) => {
      if (!this.mediaRecorder) {
        reject(new Error("Recorder is not active."));
        return;
      }
      this.mediaRecorder.onstop = async () => {
        try {
          onStatus("Converting to 24 kHz WAV...");
          const blob = new Blob(this.chunks, { type: this.mediaRecorder.mimeType || "audio/webm" });
          const dataUrl = await new Promise((resRead) => {
            const r = new FileReader();
            r.onloadend = () => resRead(r.result);
            r.readAsDataURL(blob);
          });
          if (this.stream) {
            this.stream.getTracks().forEach((t) => t.stop());
            this.stream = null;
          }
          const uploaded = await api.uploadVoice({
            project_id: projectId,
            name: name || "Microphone Voiceover",
            audio_data: dataUrl,
          });
          onStatus("Saved 24 kHz WAV");
          await this.onVoicesChanged(uploaded.voice);
          resolve(uploaded);
        } catch (err) {
          onStatus(`Error: ${err.message}`);
          reject(err);
        }
      };
      this.mediaRecorder.stop();
    });
  }
}
