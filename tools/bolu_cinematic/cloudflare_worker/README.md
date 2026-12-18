# Bolu Cloud AI Operator Guide (Internal Only — Hidden From End Users)

End users **never** see Cloudflare URLs, GCP VMs, Google Colab links, or GPU worker configs. They only enter their **Bolu License Key** in the app and click **Generate Video**.

---

### 1. Deploy Your Cloudflare Worker + D1 License Metering
```bash
cd cloudflare_worker
npx wrangler login
npx wrangler d1 create bolu-licenses
# Paste database_id into wrangler.toml and uncomment [[d1_databases]]
npx wrangler d1 execute bolu-licenses --remote --file=schema.sql
npx wrangler secret put ADMIN_SECRET
npx wrangler deploy
```

Set `BOLU_CLOUD_URL="https://bolu-cinematic-worker.<your-subdomain>.workers.dev"` in `backend/config.py` (or env) when packaging Bolu Cinematic Studio for customers.

---

### 2. Wire Your Hidden GCP / Colab GPU Behind Cloudflare (Optional Upgrade)
Run `gpu_worker/worker_server.py` on your GCP VM or Colab GPU, then link it **behind Cloudflare** using `admin_cli.py`:
```bash
python3 admin_cli.py \
  --worker-url https://bolu-cinematic-worker.<your-subdomain>.workers.dev \
  --admin-secret "$ADMIN_SECRET" \
  set-gpu-upstream --gpu-url "https://your-hidden-gcp-or-colab-url" --gpu-token "secret"
```
When connected, `POST /v1/generate` automatically renders full temporal MP4 video (`HunyuanVideo-1.5` / `LTX-Video`) through your hidden GPU and seamlessly uses Cloudflare Workers AI when no GPU upstream is attached.

---

### 3. Issue Customer License Keys (to Recoup Inference Costs)
```bash
python3 admin_cli.py \
  --worker-url https://bolu-cinematic-worker.<your-subdomain>.workers.dev \
  --admin-secret "$ADMIN_SECRET" \
  issue-license --email creator@example.com --tier pro --credits 1000
```
