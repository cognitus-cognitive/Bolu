-- Bolu Cloud AI Worker — Hosted D1 Billing, Subscription & Studio Backend Schema
-- Pricing:
--   - Sunny Voice Synthesis, AI Pictures, Scene Director & AI Script/Story Writer: FREE ($0.00)
--   - Bolu Pro 1-Year License: $25.00 / year (2500 cents)
--   - AI Video / Game Cutscene Generation (alibaba/wan-3.0): $0.90 / second (90 cents/sec, min $5.00 wallet top-up)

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

CREATE TABLE IF NOT EXISTS runtime_config (
    key TEXT PRIMARY KEY,
    value TEXT NOT NULL,
    updated_at TEXT NOT NULL
);

CREATE INDEX IF NOT EXISTS idx_usage_license ON usage_logs(license_key, created_at);
CREATE INDEX IF NOT EXISTS idx_video_usage_license ON video_usage_logs(license_key, created_at);

CREATE TABLE IF NOT EXISTS payment_orders (
    order_id TEXT PRIMARY KEY,
    payment_link_id TEXT NOT NULL DEFAULT '',
    provider TEXT NOT NULL DEFAULT 'square',
    kind TEXT NOT NULL,
    license_key TEXT NOT NULL,
    customer_email TEXT NOT NULL DEFAULT '',
    amount_cents INTEGER NOT NULL,
    status TEXT NOT NULL DEFAULT 'pending',
    created_at TEXT NOT NULL,
    fulfilled_at TEXT NOT NULL DEFAULT ''
);
CREATE INDEX IF NOT EXISTS idx_payment_orders_license ON payment_orders(license_key, created_at);

CREATE TABLE IF NOT EXISTS users (
    id TEXT PRIMARY KEY,
    email TEXT NOT NULL UNIQUE,
    display_name TEXT NOT NULL DEFAULT '',
    password_hash TEXT NOT NULL,
    recovery_hash TEXT NOT NULL DEFAULT '',
    license_key TEXT NOT NULL DEFAULT '',
    keygen_user_id TEXT NOT NULL DEFAULT '',
    keygen_license_id TEXT NOT NULL DEFAULT '',
    created_at TEXT NOT NULL,
    updated_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS machines (
    id TEXT PRIMARY KEY,
    license_key TEXT NOT NULL,
    fingerprint TEXT NOT NULL,
    hostname TEXT NOT NULL DEFAULT '',
    platform TEXT NOT NULL DEFAULT '',
    keygen_machine_id TEXT NOT NULL DEFAULT '',
    status TEXT NOT NULL DEFAULT 'active',
    last_seen_at TEXT NOT NULL,
    created_at TEXT NOT NULL,
    UNIQUE(license_key, fingerprint)
);

CREATE INDEX IF NOT EXISTS idx_users_email ON users(email);
CREATE INDEX IF NOT EXISTS idx_machines_license ON machines(license_key, fingerprint);

CREATE TABLE IF NOT EXISTS wallets (
    account_id TEXT PRIMARY KEY,
    balance_cents INTEGER NOT NULL DEFAULT 0,
    updated_at TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS wallet_transactions (
    id TEXT PRIMARY KEY,
    account_id TEXT NOT NULL,
    kind TEXT NOT NULL,
    amount_cents INTEGER NOT NULL,
    balance_after_cents INTEGER NOT NULL,
    note TEXT NOT NULL DEFAULT '',
    order_id TEXT NOT NULL DEFAULT '',
    created_at TEXT NOT NULL
);

CREATE INDEX IF NOT EXISTS idx_wallet_tx_account ON wallet_transactions(account_id, created_at);

CREATE TABLE IF NOT EXISTS password_resets (
    id TEXT PRIMARY KEY,
    email TEXT NOT NULL,
    code TEXT NOT NULL,
    expires_at TEXT NOT NULL,
    used INTEGER NOT NULL DEFAULT 0,
    created_at TEXT NOT NULL
);

CREATE INDEX IF NOT EXISTS idx_password_resets_email ON password_resets(email, created_at);
