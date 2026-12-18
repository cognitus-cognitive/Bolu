# Bolu Remote GPU Worker (Option B — $0 on Free Colab T4 or Your Own GPU)

Run real **HunyuanVideo-1.5** / **LTX-Video I2V** / **Wan 2.1** and **GRRNMAKE/Sunny** remotely on a GPU machine while keeping **Bolu Cinematic Studio** lightweight on your laptop.

---

### Option 1: Free Google Colab T4 GPU (Easiest — $0)
1. Download [`Bolu_Colab_GPU_Worker.ipynb`](./Bolu_Colab_GPU_Worker.ipynb) (or click **Download Free Colab GPU Notebook (.ipynb)** inside **Settings & DB**).
2. Upload it to [Google Colab](https://colab.research.google.com/), set **Runtime → Change runtime type → T4 GPU**, and click **Run all**.
3. Copy the printed `https://....trycloudflare.com` URL and **Bearer Token** into **Bolu Cinematic Studio → Settings & DB → Option B**, then click **Test GPU Worker**.

- **`auto` mode:** Uses `Lightricks/LTX-Video` I2V on 15 GB T4 GPUs (fast, sharp, zero OOM) and `tencent/HunyuanVideo-1.5` on 22+ GB GPUs (L4, RTX 3090/4090, A100).

---

### Option 2: Self-Hosted NVIDIA GPU Box (RunPod / Vast.ai / Workstation)
```bash
pip install torch diffusers transformers accelerate sentencepiece "imageio[ffmpeg]" pillow huggingface_hub axim-os
python3 worker_server.py \
  --host 0.0.0.0 \
  --port 8090 \
  --video-model auto \
  --hunyuan-dir tencent/HunyuanVideo-1.5 \
  --token your-secret-token
```
