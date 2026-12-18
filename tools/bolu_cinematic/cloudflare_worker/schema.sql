-- Bolu Cloud AI Worker — Hosted D1 Billing, Subscription & Studio Backend Schema
-- Pricing:
--   - Sunny Voice Synthesis & AI Pictures & Scene Director: FREE ($0.00)
--   - Bolu Pro Subscription: $25.00 / month (2500 cents)
--   - AI Video / Game Cutscene Generation (alibaba/wan-3.0): $0.99 / second (99 cents/sec)

CREATE TABLE IF NOT EXISTS licenses (
    license_key TEXT PRIMARY KEY,
    customer_email TEXT NOT NULL DEFAULT '',
    tier TEXT NOT NULL DEFAULT 'pro',
    plan_price_cents INTEGER NOT NULL DEFAULT 2500,
    subscription_status TEXT NOT NULL DEFAULT 'active',
    video_balance_cents INTEGER NOT NULL DEFAULT 0,
    stripe_customer_id TEXT NOT NULL DEFAULT '',
    stripe_subscription_id TEXT NOT NULL DEFAULT '',
    monthly_credits INTEGER NOT NULL DEFAULT 200,
    used_credits INTEGER NOT NULL DEFAULT 0,
    status TEXT NOT NULL DEFAULT 'active',
    expires_at TEXT NOT NULL DEFAULT '',
    created_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS usage_logs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    license_key TEXT NOT NULL,
    endpoint TEXT NOT NULL,
    model_id TEXT NOT NULL,
    credits_cost INTEGER NOT NULL DEFAULT 0,
    created_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS video_usage_logs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    license_key TEXT NOT NULL,
    duration_sec INTEGER NOT NULL,
    cost_cents INTEGER NOT NULL,
    model_id TEXT NOT NULL,
    resolution TEXT NOT NULL DEFAULT '720P',
    created_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS cloud_projects (
    id TEXT PRIMARY KEY,
    license_key TEXT NOT NULL DEFAULT 'FREE',
    name TEXT NOT NULL,
    description TEXT NOT NULL DEFAULT '',
    created_at TEXT NOT NULL,
    updated_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS cloud_jobs (
    id TEXT PRIMARY KEY,
    project_id TEXT NOT NULL DEFAULT '',
    license_key TEXT NOT NULL DEFAULT 'FREE',
    kind TEXT NOT NULL,
    prompt TEXT NOT NULL,
    duration_sec INTEGER NOT NULL DEFAULT 0,
    cost_cents INTEGER NOT NULL DEFAULT 0,
    status TEXT NOT NULL DEFAULT 'completed',
    created_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS runtime_config (
    key TEXT PRIMARY KEY,
    value TEXT NOT NULL,
    updated_at TEXT NOT NULL
);

CREATE INDEX IF NOT EXISTS idx_usage_license ON usage_logs(license_key, created_at);
CREATE INDEX IF NOT EXISTS idx_video_usage_license ON video_usage_logs(license_key, created_at);
CREATE INDEX IF NOT EXISTS idx_cloud_projects_license ON cloud_projects(license_key, updated_at);
CREATE INDEX IF NOT EXISTS idx_cloud_jobs_project ON cloud_jobs(project_id, created_at);
