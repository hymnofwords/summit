import { DatabaseSync } from 'node:sqlite';
import { existsSync, mkdirSync, readFileSync, writeFileSync } from 'node:fs';
import path from 'node:path';
import os from 'node:os';
import crypto from 'node:crypto';

export const APP_VERSION = JSON.parse(readFileSync(new URL('../../package.json', import.meta.url), 'utf8')).version;

export const DB_SCHEMA_VERSION = 4;
export const BACKUP_SCHEMA = 'summit.backup.2';

export const BACKUP_TABLE_SCHEMAS = {
  profile: [
    'id', 'display_name', 'experience_level', 'language', 'editor', 'weekday_minutes',
    'session_mode', 'atcoder_target', 'cf_handle', 'atcoder_handle', 'cses_handle',
    'practice_band', 'starting_stage', 'stage_override', 'setup_completed',
    'setup_blocked', 'placement_status', 'placement_confidence',
    'placement_evidence_json', 'theme', 'text_scale', 'reduced_motion', 'timezone',
    'created_at', 'updated_at'
  ],
  module_progress: [
    'module_id', 'status', 'reading_step', 'readiness_passed', 'readiness_answers_json',
    'trace_verified', 'highest_hint_level', 'code_submitted', 'exam_score',
    'exam_rubric_json', 'exam_passed', 'notes', 'updated_at',
    'author_mode_exposed', 'exam_variant', 'first_qualifying_at', 'lab_completions_json'
  ],
  attempts: [
    'id', 'problem_id', 'platform', 'started_at', 'finished_at', 'duration_sec',
    'time_to_idea_sec', 'time_to_code_sec', 'verdict', 'assistance_level',
    'verification_source', 'is_fresh', 'is_timed', 'is_independent',
    'is_delayed_transfer', 'contest_id', 'is_upsolve', 'confidence',
    'failed_hypothesis', 'proof_summary', 'error_cause', 'correction',
    'code_snippet', 'notes', 'external_submission_id', 'band_at_attempt', 'created_at',
    'intended_band', 'actual_difficulty', 'preset_time_box_sec', 'task_role',
    'band_eligible', 'band_eligibility_reason', 'skill_module_id'
  ],
  active_timers: [
    'id', 'scope_type', 'scope_id', 'started_at', 'paused_at', 'accumulated_sec',
    'target_sec', 'status', 'updated_at'
  ],
  problem_exposure: [
    'problem_id', 'exposed_reason', 'exposed_at', 'source_detail', 'highest_assistance'
  ],
  reviews: [
    'id', 'problem_id', 'module_id', 'source_attempt_id', 'schedule_type',
    'interval_index', 'interval_days', 'due_date', 'status',
    'reconstruct_prompt', 'failed_hypothesis', 'corrected_invariant',
    'completed_at', 'created_at', 'anchor_date'
  ],
  daily_plans: [
    'plan_date', 'session_mode', 'budget_minutes', 'items_json', 'rationale',
    'status', 'created_at', 'updated_at'
  ],
  contests: [
    'id', 'title', 'kind', 'duration_min', 'problem_ids_json', 'started_at',
    'expires_at', 'frozen_at', 'status', 'clock_anomaly', 'clock_anomaly_note',
    'last_monotonic_check_at', 'frozen_scoreboard_json', 'switch_log_json',
    'postmortem_json', 'created_at', 'archive_key', 'scoring_rule'
  ],
  official_ratings: [
    'id', 'platform', 'contest_id', 'contest_name', 'division', 'rated_at',
    'rating', 'rank', 'total_ranked', 'percentile', 'first_missed_task', 'notes',
    'provenance', 'is_rated'
  ],
  judge_imports: [
    'id', 'platform', 'problem_id', 'external_submission_id', 'verdict',
    'submitted_at', 'imported_at', 'raw_json'
  ],
  band_history: [
    'id', 'old_band', 'new_band', 'reason', 'sample_size', 'independent_count', 'created_at'
  ],
  placement_sessions: [
    'id', 'status', 'current_band', 'round_index', 'max_rounds', 'history_json',
    'active_pair_json', 'provisional_stage', 'provisional_band', 'confidence',
    'missing_prereqs_json', 'created_at', 'updated_at', 'cross_check_json'
  ],
  drafts: [
    'key', 'payload_json', 'updated_at'
  ],
  reservations: [
    'problem_id', 'reservation_type', 'owner_id', 'module_id', 'reserved_at', 'status'
  ],
  metadata: [
    'key', 'value', 'updated_at'
  ],
  audit_log: [
    'id', 'entity_type', 'entity_id', 'action', 'payload_json', 'created_at'
  ],
  learn_reading: [
    'section_id', 'first_opened_at', 'last_opened_at', 'scroll_pct', 'read_marked', 'read_marked_at', 'content_version'
  ],
  learn_bookmarks: [
    'id', 'section_id', 'label', 'created_at'
  ],
  learn_notes: [
    'section_id', 'body', 'updated_at'
  ],
  learn_quiz: [
    'section_id', 'question_no', 'result', 'answered_at'
  ],
  learn_checklist: [
    'level', 'target_id', 'ticked', 'ticked_at'
  ],
  learn_settings: [
    'key', 'value'
  ],
  learn_events: [
    'id', 'at', 'kind', 'problem_id', 'target_id', 'detail'
  ],
  ladder_day_progress: [
    'day', 'status', 'completed_at', 'note'
  ],
  ladder_snippets: [
    'snippet_key', 'completed', 'updated_at'
  ],
  ladder_gates: [
    'phase', 'status', 'rating_at_gate', 'note', 'updated_at'
  ],
  quant_reading: [
    'topic_id', 'section_key', 'first_opened_at', 'last_opened_at', 'read_marked', 'read_marked_at', 'content_version'
  ],
  quant_attempts: [
    'id', 'topic_id', 'task_id', 'content_version', 'task_version', 'passed', 'score',
    'hints_seen', 'revealed_before', 'submitted_json', 'details_json',
    'evidence_hash', 'evaluator', 'idempotency_key', 'attempt_at'
  ],
  quant_reveals: [
    'topic_id', 'task_id', 'revealed_at', 'reason'
  ],
  quant_reviews: [
    'id', 'topic_id', 'task_id', 'due_date', 'interval_days', 'status', 'completed_at', 'created_at'
  ],
  quant_project_reviews: [
    'id', 'topic_id', 'project_code', 'content_version', 'run_reference', 'inputs_hash',
    'author_name', 'reviewer_name', 'verdict', 'status', 'critical_errors', 'packet_json', 'reviewed_at'
  ]
};

const V2_REQUIRED_TABLES = [
  'profile', 'module_progress', 'attempts', 'active_timers', 'problem_exposure',
  'reviews', 'daily_plans', 'contests', 'official_ratings', 'judge_imports',
  'band_history', 'placement_sessions', 'metadata', 'audit_log'
];

const V3_REQUIRED_TABLES = [...V2_REQUIRED_TABLES, 'drafts', 'reservations'];

function safeAnchor(text) {
  try {
    const { day, date } = JSON.parse(text);
    return Number.isInteger(day) && day >= 1 && /^\d{4}-\d{2}-\d{2}$/.test(date) ? { day, date } : null;
  } catch {
    return null;
  }
}

const LEARN_USER_TABLES = [
  'learn_reading', 'learn_bookmarks', 'learn_notes', 'learn_quiz',
  'learn_checklist', 'learn_settings', 'learn_events'
];

const V4_REQUIRED_TABLES = [...V3_REQUIRED_TABLES, ...LEARN_USER_TABLES];

// Exported since 23 December 2026. Older v4 backups do not contain them, so they stay optional on restore.
const LADDER_TABLES = ['ladder_day_progress', 'ladder_snippets', 'ladder_gates'];
// Optional Quant Trading progress tables (never mixed into competitive solve events or older backups).
const QUANT_TABLES = ['quant_reading', 'quant_attempts', 'quant_reveals', 'quant_reviews', 'quant_project_reviews'];

export function resolveDataDir(overrideDir) {
  if (overrideDir) return path.resolve(overrideDir);
  if (process.env.SUMMIT_DATA_DIR) return path.resolve(process.env.SUMMIT_DATA_DIR);
  const localAppData = process.env.LOCALAPPDATA || path.join(os.homedir(), 'AppData', 'Local');
  return path.join(localAppData, 'Summit2');
}

/* A password is a lock on the opening screen. It does not encrypt the data on disk. */
const hashPassword = (password) => {
  const salt = crypto.randomBytes(16);
  return { salt: salt.toString('hex'), hash: crypto.scryptSync(password, salt, 32).toString('hex') };
};

const cleanPassword = (password) => {
  const text = String(password ?? '');
  if (text.length > 128) throw new Error('A password can have at most 128 characters.');
  return text;
};

export class SummitStorage {
  constructor(dataDirOverride = null) {
    this.rootDir = resolveDataDir(dataDirOverride);
    mkdirSync(this.rootDir, { recursive: true });
    this.accountsPath = path.join(this.rootDir, 'accounts.json');
    this.accountRegistry = this._loadOrInitRegistry();
    this._openActiveAccount();
  }

  _loadOrInitRegistry() {
    if (existsSync(this.accountsPath)) {
      try {
        const parsed = JSON.parse(readFileSync(this.accountsPath, 'utf8'));
        if (parsed && Array.isArray(parsed.accounts) && parsed.accounts.length > 0) {
          const validActive = parsed.accounts.some((a) => a.id === parsed.activeAccountId)
            ? parsed.activeAccountId
            : parsed.accounts[0].id;
          return { activeAccountId: validActive, accounts: parsed.accounts };
        }
      } catch {
        // Fall through to default registry if corrupt
      }
    }
    const now = new Date().toISOString();
    return {
      activeAccountId: 'acc_default',
      accounts: [
        {
          id: 'acc_default',
          username: 'Learner',
          createdAt: now,
          startDate: null,
          isLegacyRoot: true
        }
      ]
    };
  }

  _saveRegistry() {
    writeFileSync(this.accountsPath, JSON.stringify(this.accountRegistry, null, 2), 'utf8');
  }

  _getAccountDir(entry) {
    if (!entry || entry.isLegacyRoot) return this.rootDir;
    return path.join(this.rootDir, 'accounts', entry.id);
  }

  _openActiveAccount() {
    const entry = this.accountRegistry.accounts.find((a) => a.id === this.accountRegistry.activeAccountId)
      || this.accountRegistry.accounts[0];
    this.accountRegistry.activeAccountId = entry.id;
    this.dataDir = this._getAccountDir(entry);
    this.backupDir = path.join(this.dataDir, 'backups');
    mkdirSync(this.dataDir, { recursive: true });
    mkdirSync(this.backupDir, { recursive: true });
    this.dbPath = path.join(this.dataDir, 'summit.db');
    this.db = new DatabaseSync(this.dbPath);
    this.init();
  }

  init() {
    this.db.exec(`
      PRAGMA journal_mode = WAL;
      PRAGMA foreign_keys = ON;
      PRAGMA synchronous = FULL;
      PRAGMA busy_timeout = 5000;
    `);

    this.db.exec(`
      CREATE TABLE IF NOT EXISTS schema_migrations (
        version INTEGER PRIMARY KEY,
        applied_at TEXT NOT NULL
      );
    `);

    const row = this.db.prepare('SELECT MAX(version) AS v FROM schema_migrations').get();
    const currentVersion = row?.v ?? 0;

    if (currentVersion > DB_SCHEMA_VERSION) {
      throw new Error(`Database schema version ${currentVersion} is newer than supported version ${DB_SCHEMA_VERSION}.`);
    }

    if (currentVersion < 1) this.applyMigration1();
    if (currentVersion < 2) this.applyMigration2();
    if (currentVersion < 3) this.applyMigration3();
    if (currentVersion < 4) this.applyMigration4();
    this.ensureLadderTables();
    this.ensureQuantTables();
  }

  applyMigration4() {
    const now = new Date().toISOString();
    this.db.exec('BEGIN IMMEDIATE');
    try {
      this.db.exec(`
        CREATE TABLE IF NOT EXISTS learn_reading (
          section_id TEXT PRIMARY KEY,
          first_opened_at TEXT NOT NULL,
          last_opened_at TEXT NOT NULL,
          scroll_pct REAL NOT NULL DEFAULT 0,
          read_marked INTEGER NOT NULL DEFAULT 0,
          read_marked_at TEXT,
          content_version INTEGER
        );
        CREATE TABLE IF NOT EXISTS learn_bookmarks (
          id INTEGER PRIMARY KEY AUTOINCREMENT,
          section_id TEXT NOT NULL UNIQUE,
          label TEXT NOT NULL DEFAULT '',
          created_at TEXT NOT NULL
        );
        CREATE TABLE IF NOT EXISTS learn_notes (
          section_id TEXT PRIMARY KEY,
          body TEXT NOT NULL,
          updated_at TEXT NOT NULL
        );
        CREATE TABLE IF NOT EXISTS learn_quiz (
          section_id TEXT NOT NULL,
          question_no TEXT NOT NULL,
          result TEXT NOT NULL CHECK (result IN ('got-it','missed')),
          answered_at TEXT NOT NULL,
          PRIMARY KEY (section_id, question_no)
        );
        CREATE TABLE IF NOT EXISTS learn_checklist (
          level INTEGER NOT NULL,
          target_id TEXT NOT NULL,
          ticked INTEGER NOT NULL,
          ticked_at TEXT,
          PRIMARY KEY (level, target_id)
        );
        CREATE TABLE IF NOT EXISTS learn_settings (
          key TEXT PRIMARY KEY,
          value TEXT NOT NULL
        );
        CREATE TABLE IF NOT EXISTS learn_events (
          id INTEGER PRIMARY KEY AUTOINCREMENT,
          at TEXT NOT NULL,
          kind TEXT NOT NULL CHECK (kind IN ('stuck_suggest','practice_reveal','book_open')),
          problem_id TEXT,
          target_id TEXT,
          detail TEXT NOT NULL DEFAULT ''
        );
      `);
      this.db.prepare('INSERT INTO schema_migrations (version, applied_at) VALUES (4, ?)').run(now);
      this.db.exec('COMMIT');
    } catch (err) {
      this.db.exec('ROLLBACK');
      throw err;
    }
  }

  ensureLadderTables() {
    this.db.exec(`
      CREATE TABLE IF NOT EXISTS ladder_day_progress (
        day INTEGER PRIMARY KEY,
        status TEXT NOT NULL DEFAULT 'done',
        completed_at TEXT NOT NULL DEFAULT '',
        note TEXT NOT NULL DEFAULT ''
      );
      CREATE TABLE IF NOT EXISTS ladder_snippets (
        snippet_key TEXT PRIMARY KEY,
        completed INTEGER NOT NULL DEFAULT 1,
        updated_at TEXT NOT NULL
      );
      CREATE TABLE IF NOT EXISTS ladder_gates (
        phase INTEGER PRIMARY KEY,
        status TEXT NOT NULL DEFAULT 'passed',
        rating_at_gate INTEGER,
        note TEXT NOT NULL DEFAULT '',
        updated_at TEXT NOT NULL
      );
    `);
  }

  ensureQuantTables() {
    this.db.exec(`
      CREATE TABLE IF NOT EXISTS quant_reading (
        topic_id TEXT NOT NULL,
        section_key TEXT NOT NULL,
        first_opened_at TEXT NOT NULL,
        last_opened_at TEXT NOT NULL,
        read_marked INTEGER NOT NULL DEFAULT 0,
        read_marked_at TEXT,
        content_version INTEGER NOT NULL DEFAULT 1,
        PRIMARY KEY (topic_id, section_key)
      );
      CREATE TABLE IF NOT EXISTS quant_attempts (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        topic_id TEXT NOT NULL,
        task_id TEXT NOT NULL,
        content_version INTEGER NOT NULL DEFAULT 1,
        task_version INTEGER NOT NULL DEFAULT 1,
        passed INTEGER NOT NULL CHECK (passed IN (0, 1)),
        score INTEGER NOT NULL DEFAULT 0,
        hints_seen INTEGER NOT NULL DEFAULT 0,
        revealed_before INTEGER NOT NULL DEFAULT 0 CHECK (revealed_before IN (0, 1)),
        submitted_json TEXT NOT NULL DEFAULT '{}',
        details_json TEXT NOT NULL DEFAULT '[]',
        evidence_hash TEXT NOT NULL DEFAULT '',
        evaluator TEXT NOT NULL DEFAULT 'summit-quant-deterministic-v1',
        idempotency_key TEXT UNIQUE,
        attempt_at TEXT NOT NULL
      );
      CREATE INDEX IF NOT EXISTS idx_quant_attempts_topic ON quant_attempts(topic_id, task_id);
      CREATE TABLE IF NOT EXISTS quant_reveals (
        topic_id TEXT NOT NULL,
        task_id TEXT NOT NULL,
        revealed_at TEXT NOT NULL,
        reason TEXT NOT NULL DEFAULT 'requested',
        PRIMARY KEY (topic_id, task_id)
      );
      CREATE TABLE IF NOT EXISTS quant_reviews (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        topic_id TEXT NOT NULL,
        task_id TEXT NOT NULL,
        due_date TEXT NOT NULL,
        interval_days INTEGER NOT NULL DEFAULT 1,
        status TEXT NOT NULL DEFAULT 'pending',
        completed_at TEXT,
        created_at TEXT NOT NULL
      );
      CREATE TABLE IF NOT EXISTS quant_project_reviews (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        topic_id TEXT NOT NULL,
        project_code TEXT NOT NULL,
        content_version INTEGER NOT NULL DEFAULT 1,
        run_reference TEXT NOT NULL,
        inputs_hash TEXT NOT NULL,
        author_name TEXT NOT NULL,
        reviewer_name TEXT NOT NULL,
        verdict TEXT NOT NULL,
        status TEXT NOT NULL,
        critical_errors INTEGER NOT NULL DEFAULT 0,
        packet_json TEXT NOT NULL DEFAULT '{}',
        reviewed_at TEXT NOT NULL
      );
      CREATE INDEX IF NOT EXISTS idx_quant_project_reviews_topic ON quant_project_reviews(topic_id);
    `);
  }

  applyMigration1() {
    const now = new Date().toISOString();
    this.db.exec('BEGIN IMMEDIATE');
    try {
      this.db.exec(`
        CREATE TABLE IF NOT EXISTS profile (
          id INTEGER PRIMARY KEY CHECK (id = 1),
          display_name TEXT NOT NULL DEFAULT 'Learner',
          experience_level TEXT NOT NULL DEFAULT 'beginner',
          language TEXT NOT NULL DEFAULT 'C++20',
          editor TEXT NOT NULL DEFAULT 'VS Code',
          weekday_minutes INTEGER NOT NULL DEFAULT 90,
          session_mode TEXT NOT NULL DEFAULT 'standard',
          atcoder_target INTEGER NOT NULL DEFAULT 2400,
          cf_handle TEXT NOT NULL DEFAULT '',
          atcoder_handle TEXT NOT NULL DEFAULT '',
          cses_handle TEXT NOT NULL DEFAULT '',
          practice_band INTEGER NOT NULL DEFAULT 800,
          starting_stage TEXT NOT NULL DEFAULT 'A',
          stage_override TEXT,
          setup_completed INTEGER NOT NULL DEFAULT 0,
          setup_blocked INTEGER NOT NULL DEFAULT 0,
          placement_status TEXT NOT NULL DEFAULT 'not_started',
          placement_confidence TEXT NOT NULL DEFAULT 'unknown',
          placement_evidence_json TEXT NOT NULL DEFAULT '{}',
          theme TEXT NOT NULL DEFAULT 'dark',
          text_scale INTEGER NOT NULL DEFAULT 100,
          reduced_motion INTEGER NOT NULL DEFAULT 0,
          timezone TEXT NOT NULL DEFAULT 'UTC',
          created_at TEXT NOT NULL,
          updated_at TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS module_progress (
          module_id TEXT PRIMARY KEY,
          status TEXT NOT NULL DEFAULT 'not_started',
          reading_step INTEGER NOT NULL DEFAULT 1,
          readiness_passed INTEGER NOT NULL DEFAULT 0,
          readiness_answers_json TEXT NOT NULL DEFAULT '{}',
          trace_verified INTEGER NOT NULL DEFAULT 0,
          highest_hint_level INTEGER NOT NULL DEFAULT 0,
          code_submitted INTEGER NOT NULL DEFAULT 0,
          exam_score INTEGER,
          exam_rubric_json TEXT NOT NULL DEFAULT '{}',
          exam_passed INTEGER NOT NULL DEFAULT 0,
          notes TEXT NOT NULL DEFAULT '',
          updated_at TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS attempts (
          id INTEGER PRIMARY KEY AUTOINCREMENT,
          problem_id TEXT NOT NULL,
          platform TEXT NOT NULL,
          started_at TEXT NOT NULL,
          finished_at TEXT,
          duration_sec INTEGER NOT NULL DEFAULT 0,
          time_to_idea_sec INTEGER,
          time_to_code_sec INTEGER,
          verdict TEXT NOT NULL,
          assistance_level TEXT NOT NULL DEFAULT 'none',
          verification_source TEXT NOT NULL DEFAULT 'manual',
          is_fresh INTEGER NOT NULL DEFAULT 1,
          is_timed INTEGER NOT NULL DEFAULT 1,
          is_independent INTEGER NOT NULL DEFAULT 0,
          is_delayed_transfer INTEGER NOT NULL DEFAULT 0,
          contest_id TEXT,
          is_upsolve INTEGER NOT NULL DEFAULT 0,
          confidence INTEGER,
          failed_hypothesis TEXT NOT NULL DEFAULT '',
          proof_summary TEXT NOT NULL DEFAULT '',
          error_cause TEXT NOT NULL DEFAULT '',
          correction TEXT NOT NULL DEFAULT '',
          code_snippet TEXT NOT NULL DEFAULT '',
          notes TEXT NOT NULL DEFAULT '',
          external_submission_id TEXT,
          band_at_attempt INTEGER,
          created_at TEXT NOT NULL
        );
        CREATE INDEX IF NOT EXISTS idx_attempts_problem ON attempts(problem_id);
        CREATE INDEX IF NOT EXISTS idx_attempts_contest ON attempts(contest_id);
        CREATE INDEX IF NOT EXISTS idx_attempts_created ON attempts(created_at);

        CREATE TABLE IF NOT EXISTS active_timers (
          id TEXT PRIMARY KEY,
          scope_type TEXT NOT NULL,
          scope_id TEXT NOT NULL,
          started_at TEXT NOT NULL,
          paused_at TEXT,
          accumulated_sec INTEGER NOT NULL DEFAULT 0,
          target_sec INTEGER NOT NULL DEFAULT 0,
          status TEXT NOT NULL DEFAULT 'running',
          updated_at TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS problem_exposure (
          problem_id TEXT PRIMARY KEY,
          exposed_reason TEXT NOT NULL,
          exposed_at TEXT NOT NULL,
          source_detail TEXT NOT NULL DEFAULT ''
        );

        CREATE TABLE IF NOT EXISTS reviews (
          id INTEGER PRIMARY KEY AUTOINCREMENT,
          problem_id TEXT NOT NULL,
          module_id TEXT,
          source_attempt_id INTEGER,
          schedule_type TEXT NOT NULL,
          interval_index INTEGER NOT NULL DEFAULT 0,
          interval_days INTEGER NOT NULL,
          due_date TEXT NOT NULL,
          status TEXT NOT NULL DEFAULT 'pending',
          reconstruct_prompt TEXT NOT NULL DEFAULT '',
          failed_hypothesis TEXT NOT NULL DEFAULT '',
          corrected_invariant TEXT NOT NULL DEFAULT '',
          completed_at TEXT,
          created_at TEXT NOT NULL
        );
        CREATE INDEX IF NOT EXISTS idx_reviews_due ON reviews(status, due_date);

        CREATE TABLE IF NOT EXISTS daily_plans (
          plan_date TEXT PRIMARY KEY,
          session_mode TEXT NOT NULL,
          budget_minutes INTEGER NOT NULL,
          items_json TEXT NOT NULL,
          rationale TEXT NOT NULL DEFAULT '',
          status TEXT NOT NULL DEFAULT 'active',
          created_at TEXT NOT NULL,
          updated_at TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS contests (
          id TEXT PRIMARY KEY,
          title TEXT NOT NULL,
          kind TEXT NOT NULL,
          duration_min INTEGER NOT NULL,
          problem_ids_json TEXT NOT NULL,
          started_at TEXT,
          expires_at TEXT,
          frozen_at TEXT,
          status TEXT NOT NULL DEFAULT 'setup',
          clock_anomaly INTEGER NOT NULL DEFAULT 0,
          clock_anomaly_note TEXT NOT NULL DEFAULT '',
          last_monotonic_check_at TEXT,
          frozen_scoreboard_json TEXT NOT NULL DEFAULT '{}',
          switch_log_json TEXT NOT NULL DEFAULT '[]',
          postmortem_json TEXT NOT NULL DEFAULT '{}',
          created_at TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS official_ratings (
          id INTEGER PRIMARY KEY AUTOINCREMENT,
          platform TEXT NOT NULL,
          contest_id TEXT NOT NULL,
          contest_name TEXT NOT NULL,
          division TEXT NOT NULL DEFAULT 'CF',
          rated_at TEXT NOT NULL,
          rating INTEGER NOT NULL,
          rank INTEGER,
          total_ranked INTEGER,
          percentile REAL,
          first_missed_task TEXT NOT NULL DEFAULT '',
          notes TEXT NOT NULL DEFAULT '',
          UNIQUE(platform, contest_id)
        );

        CREATE TABLE IF NOT EXISTS judge_imports (
          id INTEGER PRIMARY KEY AUTOINCREMENT,
          platform TEXT NOT NULL,
          problem_id TEXT NOT NULL,
          external_submission_id TEXT NOT NULL,
          verdict TEXT NOT NULL,
          submitted_at TEXT NOT NULL,
          imported_at TEXT NOT NULL,
          raw_json TEXT NOT NULL DEFAULT '{}',
          UNIQUE(platform, problem_id, external_submission_id)
        );

        CREATE TABLE IF NOT EXISTS band_history (
          id INTEGER PRIMARY KEY AUTOINCREMENT,
          old_band INTEGER NOT NULL,
          new_band INTEGER NOT NULL,
          reason TEXT NOT NULL,
          sample_size INTEGER NOT NULL,
          independent_count INTEGER NOT NULL,
          created_at TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS audit_log (
          id INTEGER PRIMARY KEY AUTOINCREMENT,
          entity_type TEXT NOT NULL,
          entity_id TEXT NOT NULL,
          action TEXT NOT NULL,
          payload_json TEXT NOT NULL DEFAULT '{}',
          created_at TEXT NOT NULL
        );
      `);

      this.db.prepare(
        `INSERT OR IGNORE INTO profile (id, created_at, updated_at, timezone) VALUES (1, ?, ?, ?)`
      ).run(now, now, Intl.DateTimeFormat().resolvedOptions().timeZone || 'UTC');

      this.db.prepare('INSERT INTO schema_migrations (version, applied_at) VALUES (1, ?)').run(now);
      this.db.exec('COMMIT');
    } catch (err) {
      this.db.exec('ROLLBACK');
      throw err;
    }
  }

  applyMigration2() {
    const now = new Date().toISOString();
    this.db.exec('BEGIN IMMEDIATE');
    try {
      this.db.exec(`
        CREATE TABLE IF NOT EXISTS placement_sessions (
          id TEXT PRIMARY KEY,
          status TEXT NOT NULL DEFAULT 'in_progress',
          current_band INTEGER NOT NULL,
          round_index INTEGER NOT NULL DEFAULT 0,
          max_rounds INTEGER NOT NULL DEFAULT 3,
          history_json TEXT NOT NULL DEFAULT '[]',
          active_pair_json TEXT NOT NULL DEFAULT '[]',
          provisional_stage TEXT,
          provisional_band INTEGER,
          confidence TEXT NOT NULL DEFAULT 'unknown',
          missing_prereqs_json TEXT NOT NULL DEFAULT '[]',
          created_at TEXT NOT NULL,
          updated_at TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS metadata (
          key TEXT PRIMARY KEY,
          value TEXT NOT NULL,
          updated_at TEXT NOT NULL
        );
      `);
      this.db.prepare('INSERT INTO schema_migrations (version, applied_at) VALUES (2, ?)').run(now);
      this.db.exec('COMMIT');
    } catch (err) {
      this.db.exec('ROLLBACK');
      throw err;
    }
  }

  applyMigration3() {
    const now = new Date().toISOString();
    const safeAlter = (sql) => {
      try { this.db.exec(sql); } catch { /* column already exists */ }
    };
    this.db.exec('BEGIN IMMEDIATE');
    try {
      safeAlter(`ALTER TABLE module_progress ADD COLUMN author_mode_exposed INTEGER NOT NULL DEFAULT 0`);
      safeAlter(`ALTER TABLE module_progress ADD COLUMN exam_variant TEXT NOT NULL DEFAULT 'primary'`);
      safeAlter(`ALTER TABLE module_progress ADD COLUMN first_qualifying_at TEXT`);
      safeAlter(`ALTER TABLE module_progress ADD COLUMN lab_completions_json TEXT NOT NULL DEFAULT '[]'`);

      safeAlter(`ALTER TABLE attempts ADD COLUMN intended_band INTEGER`);
      safeAlter(`ALTER TABLE attempts ADD COLUMN actual_difficulty INTEGER`);
      safeAlter(`ALTER TABLE attempts ADD COLUMN preset_time_box_sec INTEGER`);
      safeAlter(`ALTER TABLE attempts ADD COLUMN task_role TEXT NOT NULL DEFAULT ''`);
      safeAlter(`ALTER TABLE attempts ADD COLUMN band_eligible INTEGER NOT NULL DEFAULT 0`);
      safeAlter(`ALTER TABLE attempts ADD COLUMN band_eligibility_reason TEXT NOT NULL DEFAULT ''`);
      safeAlter(`ALTER TABLE attempts ADD COLUMN skill_module_id TEXT`);

      safeAlter(`ALTER TABLE problem_exposure ADD COLUMN highest_assistance TEXT NOT NULL DEFAULT 'none'`);
      safeAlter(`ALTER TABLE reviews ADD COLUMN anchor_date TEXT`);
      safeAlter(`ALTER TABLE contests ADD COLUMN archive_key TEXT`);
      safeAlter(`ALTER TABLE contests ADD COLUMN scoring_rule TEXT NOT NULL DEFAULT 'icpc_20m_penalty'`);
      safeAlter(`ALTER TABLE official_ratings ADD COLUMN provenance TEXT NOT NULL DEFAULT 'manual'`);
      safeAlter(`ALTER TABLE official_ratings ADD COLUMN is_rated INTEGER NOT NULL DEFAULT 1`);
      safeAlter(`ALTER TABLE placement_sessions ADD COLUMN cross_check_json TEXT NOT NULL DEFAULT '{}'`);

      this.db.exec(`
        CREATE TABLE IF NOT EXISTS drafts (
          key TEXT PRIMARY KEY,
          payload_json TEXT NOT NULL,
          updated_at TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS reservations (
          problem_id TEXT PRIMARY KEY,
          reservation_type TEXT NOT NULL,
          owner_id TEXT NOT NULL,
          module_id TEXT,
          reserved_at TEXT NOT NULL,
          status TEXT NOT NULL DEFAULT 'active'
        );
        CREATE INDEX IF NOT EXISTS idx_reservations_owner ON reservations(reservation_type, owner_id);
        CREATE INDEX IF NOT EXISTS idx_attempts_platform_fresh ON attempts(platform, is_fresh, band_eligible, created_at);
      `);

      this.db.prepare('INSERT INTO schema_migrations (version, applied_at) VALUES (3, ?)').run(now);
      this.db.exec('COMMIT');
    } catch (err) {
      this.db.exec('ROLLBACK');
      throw err;
    }
  }

  close() {
    this.db.close();
  }

  logAudit(entityType, entityId, action, payload = {}, timestamp = new Date().toISOString()) {
    this.db.prepare(
      `INSERT INTO audit_log (entity_type, entity_id, action, payload_json, created_at) VALUES (?, ?, ?, ?, ?)`
    ).run(entityType, String(entityId), action, JSON.stringify(payload), timestamp);
  }

  getProfile() {
    const row = this.db.prepare('SELECT * FROM profile WHERE id = 1').get();
    return {
      ...row,
      setup_completed: Boolean(row.setup_completed),
      setup_blocked: Boolean(row.setup_blocked),
      reduced_motion: Boolean(row.reduced_motion),
      placement_evidence: safeJsonParse(row.placement_evidence_json, {})
    };
  }

  updateProfile(patch, now = new Date().toISOString()) {
    const allowed = [
      'display_name', 'experience_level', 'language', 'editor', 'weekday_minutes',
      'session_mode', 'atcoder_target', 'cf_handle', 'atcoder_handle', 'cses_handle',
      'practice_band', 'starting_stage', 'stage_override', 'setup_completed',
      'setup_blocked', 'placement_status', 'placement_confidence',
      'placement_evidence_json', 'theme', 'text_scale', 'reduced_motion', 'timezone'
    ];
    const sets = [];
    const params = [];
    for (const [k, v] of Object.entries(patch)) {
      if (k === 'placement_evidence') {
        sets.push('placement_evidence_json = ?');
        params.push(JSON.stringify(v));
        continue;
      }
      if (!allowed.includes(k)) continue;
      sets.push(`${k} = ?`);
      if (typeof v === 'boolean') params.push(v ? 1 : 0);
      else params.push(v);
    }
    if (sets.length === 0) return this.getProfile();
    sets.push('updated_at = ?');
    params.push(now);
    this.db.prepare(`UPDATE profile SET ${sets.join(', ')} WHERE id = 1`).run(...params);
    this.logAudit('profile', '1', 'update', patch, now);
    const updated = this.getProfile();
    if (patch.display_name) {
      const active = this.accountRegistry.accounts.find((a) => a.id === this.accountRegistry.activeAccountId);
      if (active && active.username !== updated.display_name) {
        active.username = updated.display_name;
        this._saveRegistry();
      }
    }
    return updated;
  }

  // ==================== ACCOUNTS, START DATE & FULL PROGRESS RESET ====================

  ensureAccountStartDate(todayDate, nowIso = new Date().toISOString()) {
    const existing = this.getMeta('account_start_date');
    if (existing && /^\d{4}-\d{2}-\d{2}$/.test(existing)) {
      const active = this.accountRegistry.accounts.find((a) => a.id === this.accountRegistry.activeAccountId);
      if (active && active.startDate !== existing) {
        active.startDate = existing;
        this._saveRegistry();
      }
      return existing;
    }
    const cleanDate = /^\d{4}-\d{2}-\d{2}$/.test(String(todayDate || ''))
      ? todayDate
      : nowIso.slice(0, 10);
    this.setMeta('account_start_date', cleanDate, nowIso);
    const active = this.accountRegistry.accounts.find((a) => a.id === this.accountRegistry.activeAccountId);
    if (active) {
      active.startDate = cleanDate;
      this._saveRegistry();
    }
    return cleanDate;
  }

  /** The Ladder day an account was placed on and the date of that choice. Null means Day 1 on the start date. */
  getDayAnchor() {
    return safeAnchor(this.getMeta('ladder_day_anchor'));
  }

  setDayAnchor(anchor, nowIso) {
    this.setMeta('ladder_day_anchor', JSON.stringify(anchor), nowIso);
  }

  getAccountState(todayDate, nowIso = new Date().toISOString()) {
    const profile = this.getProfile();
    const startDate = this.ensureAccountStartDate(todayDate, nowIso);
    const active = this.accountRegistry.accounts.find((a) => a.id === this.accountRegistry.activeAccountId)
      || this.accountRegistry.accounts[0];
    let dirty = false;
    if (active.username !== profile.display_name) {
      active.username = profile.display_name;
      dirty = true;
    }
    if (active.startDate !== startDate) {
      active.startDate = startDate;
      dirty = true;
    }
    const dayAnchor = this.getDayAnchor();
    if (JSON.stringify(active.dayAnchor ?? null) !== JSON.stringify(dayAnchor)) {
      active.dayAnchor = dayAnchor;
      dirty = true;
    }
    if (dirty) this._saveRegistry();

    const metaCreated = this.getMeta('account_created');
    const accountCreated = metaCreated === '1'
      || active.id !== 'acc_default'
      || Boolean(profile.setup_completed)
      || (profile.display_name && profile.display_name !== 'Learner');

    return {
      activeAccountId: active.id,
      accountCreated,
      username: profile.display_name,
      startDate,
      createdAt: active.createdAt || profile.created_at,
      setupCompleted: Boolean(profile.setup_completed),
      accounts: this.accountRegistry.accounts.map((a) => ({
        id: a.id,
        username: a.username,
        createdAt: a.createdAt,
        startDate: a.startDate,
        dayAnchor: a.dayAnchor ?? null,
        hasPassword: Boolean(a.password),
        isActive: a.id === active.id
      }))
    };
  }

  /** True when the account has no password, or this is it. */
  verifyPassword(accountId, password) {
    const stored = this.accountRegistry.accounts.find((a) => a.id === accountId)?.password;
    if (!stored) return true;
    const given = crypto.scryptSync(String(password ?? ''), Buffer.from(stored.salt, 'hex'), 32);
    return crypto.timingSafeEqual(given, Buffer.from(stored.hash, 'hex'));
  }

  /** An empty password removes the lock. */
  setPassword(accountId, password) {
    const entry = this.accountRegistry.accounts.find((a) => a.id === accountId);
    const text = cleanPassword(password);
    if (text) entry.password = hashPassword(text);
    else delete entry.password;
    this._saveRegistry();
  }

  /** The account a name and password open. `known` tells a wrong password from a wrong name. */
  findLogin(username, password) {
    const name = String(username ?? '').trim().toLowerCase();
    const active = this.accountRegistry.activeAccountId;
    const named = this.accountRegistry.accounts
      .filter((a) => String(a.username).toLowerCase() === name)
      .sort((a, b) => (b.id === active) - (a.id === active));
    return { id: named.find((a) => this.verifyPassword(a.id, password))?.id ?? null, known: named.length > 0 };
  }

  createAccount(
    { username, password = '', language = 'C++20', experienceLevel = 'beginner', timezone = null },
    { todayDate, nowIso = new Date().toISOString(), claimDefaultIfUninitialized = false } = {}
  ) {
    const cleanName = String(username || '').trim().slice(0, 48);
    if (!cleanName) {
      throw new Error('Please enter an account name.');
    }
    const lock = cleanPassword(password);
    const cleanLang = String(language || 'C++20').trim().slice(0, 32) || 'C++20';
    const cleanExp = ['beginner', 'intermediate', 'experienced'].includes(experienceLevel)
      ? experienceLevel
      : 'beginner';
    const cleanDate = /^\d{4}-\d{2}-\d{2}$/.test(String(todayDate || ''))
      ? todayDate
      : nowIso.slice(0, 10);

    const isDefaultUnclaimed = claimDefaultIfUninitialized
      && this.accountRegistry.activeAccountId === 'acc_default'
      && this.getMeta('account_created') !== '1';

    const others = this.accountRegistry.accounts.filter((a) => !(isDefaultUnclaimed && a.id === 'acc_default'));
    if (others.some((a) => String(a.username).toLowerCase() === cleanName.toLowerCase())) {
      throw new Error(`An account named "${cleanName}" already exists. Choose another name.`);
    }

    if (isDefaultUnclaimed) {
      // Naming a profile that already holds work must not move its Day 1.
      const started = this.getMeta('account_start_date');
      const used = ['attempts', 'ladder_day_progress', 'ladder_snippets', 'module_progress']
        .some((table) => this.db.prepare(`SELECT 1 FROM ${table} LIMIT 1`).get());
      const startDate = used && started ? started : cleanDate;
      const patch = { display_name: cleanName, language: cleanLang, experience_level: cleanExp };
      if (timezone) patch.timezone = String(timezone).trim();
      this.updateProfile(patch, nowIso);
      this.setMeta('account_created', '1', nowIso);
      this.setMeta('account_start_date', startDate, nowIso);
      const active = this.accountRegistry.accounts.find((a) => a.id === 'acc_default');
      if (active) {
        active.username = cleanName;
        active.startDate = startDate;
      }
      this.setPassword('acc_default', lock);
      this.logAudit('account', 'acc_default', 'create', { username: cleanName, startDate }, nowIso);
      return this.getAccountState(cleanDate, nowIso);
    }

    const id = `acc_${crypto.randomBytes(5).toString('hex')}`;
    const entry = {
      id,
      username: cleanName,
      createdAt: nowIso,
      startDate: cleanDate,
      isLegacyRoot: false,
      ...(lock ? { password: hashPassword(lock) } : {})
    };
    this.accountRegistry.accounts.push(entry);
    this.accountRegistry.activeAccountId = id;
    this._saveRegistry();

    this.db.close();
    this._openActiveAccount();

    const patch = { display_name: cleanName, language: cleanLang, experience_level: cleanExp };
    if (timezone) patch.timezone = String(timezone).trim();
    this.updateProfile(patch, nowIso);
    this.setMeta('account_created', '1', nowIso);
    this.setMeta('account_start_date', cleanDate, nowIso);
    this.logAudit('account', id, 'create', { username: cleanName, startDate: cleanDate }, nowIso);
    return this.getAccountState(cleanDate, nowIso);
  }

  switchAccount(accountId, { todayDate, nowIso = new Date().toISOString() } = {}) {
    const target = this.accountRegistry.accounts.find((a) => a.id === accountId);
    if (!target) {
      throw new Error(`Account "${accountId}" was not found.`);
    }
    if (target.id !== this.accountRegistry.activeAccountId) {
      this.db.close();
      this.accountRegistry.activeAccountId = target.id;
      this._saveRegistry();
      this._openActiveAccount();
    }
    const cleanDate = /^\d{4}-\d{2}-\d{2}$/.test(String(todayDate || ''))
      ? todayDate
      : nowIso.slice(0, 10);
    return this.getAccountState(cleanDate, nowIso);
  }

  resetProgress({ todayDate, nowIso = new Date().toISOString() } = {}) {
    const cleanDate = /^\d{4}-\d{2}-\d{2}$/.test(String(todayDate || ''))
      ? todayDate
      : nowIso.slice(0, 10);

    // Save a safety recovery copy before wiping progress
    const stamp = nowIso.replace(/[:.]/g, '-');
    const recoveryFile = path.join(this.backupDir, `pre-reset-${stamp}.json`);
    const snapshot = this.exportBackup(nowIso);
    writeFileSync(recoveryFile, JSON.stringify(snapshot, null, 2), 'utf8');

    const progressTables = [
      'module_progress', 'attempts', 'active_timers', 'problem_exposure',
      'reviews', 'daily_plans', 'contests', 'official_ratings', 'judge_imports',
      'band_history', 'placement_sessions', 'drafts', 'reservations',
      'ladder_day_progress', 'ladder_snippets', 'ladder_gates',
      ...LEARN_USER_TABLES
    ];

    this.db.exec('BEGIN IMMEDIATE');
    try {
      for (const table of progressTables) {
        this.db.exec(`DELETE FROM ${table}`);
      }
      this.db.prepare(`
        UPDATE profile
        SET experience_level = 'beginner',
            weekday_minutes = 90,
            session_mode = 'standard',
            atcoder_target = 2400,
            practice_band = 800,
            starting_stage = 'A',
            stage_override = NULL,
            setup_completed = 0,
            setup_blocked = 0,
            placement_status = 'not_started',
            placement_confidence = 'unknown',
            placement_evidence_json = '{}',
            updated_at = ?
        WHERE id = 1
      `).run(nowIso);
      this.setMeta('account_created', '1', nowIso);
      this.setMeta('account_start_date', cleanDate, nowIso);
      this.db.exec("DELETE FROM metadata WHERE key = 'ladder_day_anchor'");
      this.setMeta('last_reset_at', nowIso, nowIso);
      this.logAudit('account', this.accountRegistry.activeAccountId, 'reset_progress', { startDate: cleanDate, recoveryFile }, nowIso);
      this.db.exec('COMMIT');
    } catch (err) {
      this.db.exec('ROLLBACK');
      throw err;
    }

    const active = this.accountRegistry.accounts.find((a) => a.id === this.accountRegistry.activeAccountId);
    if (active) {
      active.startDate = cleanDate;
      this._saveRegistry();
    }

    return {
      reset: true,
      recoveryFile,
      profile: this.getProfile(),
      account: this.getAccountState(cleanDate, nowIso)
    };
  }

  getMeta(key, fallback = null) {
    const row = this.db.prepare('SELECT value FROM metadata WHERE key = ?').get(key);
    return row ? row.value : fallback;
  }

  setMeta(key, value, now = new Date().toISOString()) {
    this.db.prepare(
      `INSERT INTO metadata (key, value, updated_at) VALUES (?, ?, ?)
       ON CONFLICT(key) DO UPDATE SET value = excluded.value, updated_at = excluded.updated_at`
    ).run(key, String(value), now);
  }

  // ==================== DRAFTS (R01-11) ====================

  getDraft(key) {
    const row = this.db.prepare('SELECT payload_json, updated_at FROM drafts WHERE key = ?').get(key);
    if (!row) return null;
    return { key, payload: safeJsonParse(row.payload_json, {}), updatedAt: row.updated_at };
  }

  saveDraft(key, payload, now = new Date().toISOString()) {
    this.db.prepare(
      `INSERT INTO drafts (key, payload_json, updated_at) VALUES (?, ?, ?)
       ON CONFLICT(key) DO UPDATE SET payload_json = excluded.payload_json, updated_at = excluded.updated_at`
    ).run(key, JSON.stringify(payload || {}), now);
    return { key, saved: true, updatedAt: now };
  }

  deleteDraft(key) {
    this.db.prepare('DELETE FROM drafts WHERE key = ?').run(key);
  }

  // ==================== LEARN USER STATE (PER ACCOUNT, §13) ====================

  getLearnSettings() {
    const rows = this.db.prepare('SELECT key, value FROM learn_settings').all();
    const map = Object.fromEntries(rows.map((r) => [r.key, r.value]));
    return {
      maxLevelMode: map.maxLevelMode ?? 'mine',
      includeBeyond: map.includeBeyond === '1',
      showDrafts: map.showDrafts === undefined ? true : map.showDrafts === '1', // D5 pilot default: ON
      collapseAboveLevel: map.collapseAboveLevel === '1' // G2: default false (opening an article counts as consent)
    };
  }

  updateLearnSettings(patch = {}) {
    const stmt = this.db.prepare(
      `INSERT INTO learn_settings (key, value) VALUES (?, ?)
       ON CONFLICT(key) DO UPDATE SET value = excluded.value`
    );
    if (patch.maxLevelMode !== undefined) {
      const v = String(patch.maxLevelMode);
      if (v === 'mine' || v === 'all' || /^[0-8]$/.test(v)) {
        stmt.run('maxLevelMode', v);
      }
    }
    if (patch.includeBeyond !== undefined) {
      stmt.run('includeBeyond', patch.includeBeyond ? '1' : '0');
    }
    if (patch.showDrafts !== undefined) {
      stmt.run('showDrafts', patch.showDrafts ? '1' : '0');
    }
    if (patch.collapseAboveLevel !== undefined) {
      stmt.run('collapseAboveLevel', patch.collapseAboveLevel ? '1' : '0');
    }
    return this.getLearnSettings();
  }

  getLearnSectionState(sectionId) {
    const reading = this.db.prepare('SELECT * FROM learn_reading WHERE section_id = ?').get(sectionId);
    const bm = this.db.prepare('SELECT * FROM learn_bookmarks WHERE section_id = ?').get(sectionId);
    const note = this.db.prepare('SELECT body, updated_at FROM learn_notes WHERE section_id = ?').get(sectionId);
    const quiz = this.db.prepare('SELECT question_no, result, answered_at FROM learn_quiz WHERE section_id = ? ORDER BY answered_at ASC').all(sectionId);
    return {
      sectionId,
      read: Boolean(reading?.read_marked),
      readMarkedAt: reading?.read_marked_at || null,
      contentVersion: reading?.content_version ?? null,
      scrollPct: reading?.scroll_pct ?? 0,
      firstOpenedAt: reading?.first_opened_at || null,
      lastOpenedAt: reading?.last_opened_at || null,
      bookmarked: Boolean(bm),
      bookmarkLabel: bm?.label || '',
      note: note?.body || '',
      noteUpdatedAt: note?.updated_at || null,
      quiz: quiz.map((q) => ({
        questionKey: String(q.question_no),
        questionNo: q.question_no,
        result: q.result,
        answeredAt: q.answered_at
      }))
    };
  }

  getLearnReadSectionSet() {
    const rows = this.db.prepare('SELECT section_id, content_version FROM learn_reading WHERE read_marked = 1').all();
    return new Map(rows.map((r) => [r.section_id, r.content_version]));
  }

  saveLearnReading({ sectionId, scrollPct = undefined, read = undefined, contentVersion = null }, nowIso = new Date().toISOString()) {
    const existing = this.db.prepare('SELECT * FROM learn_reading WHERE section_id = ?').get(sectionId);
    const nextScroll = scrollPct !== undefined && Number.isFinite(Number(scrollPct))
      ? Math.max(0, Math.min(100, Number(scrollPct)))
      : (existing?.scroll_pct ?? 0);
    const nextRead = read !== undefined ? (read ? 1 : 0) : (existing?.read_marked ?? 0);
    const nextReadAt = read !== undefined
      ? (read ? nowIso : null)
      : (existing?.read_marked_at ?? null);
    const nextVer = read ? (contentVersion ?? existing?.content_version ?? null) : (existing?.content_version ?? contentVersion ?? null);

    this.db.prepare(`
      INSERT INTO learn_reading (section_id, first_opened_at, last_opened_at, scroll_pct, read_marked, read_marked_at, content_version)
      VALUES (?, ?, ?, ?, ?, ?, ?)
      ON CONFLICT(section_id) DO UPDATE SET
        last_opened_at = excluded.last_opened_at,
        scroll_pct = excluded.scroll_pct,
        read_marked = excluded.read_marked,
        read_marked_at = excluded.read_marked_at,
        content_version = excluded.content_version
    `).run(sectionId, existing?.first_opened_at || nowIso, nowIso, nextScroll, nextRead, nextReadAt, nextVer);
    return this.getLearnSectionState(sectionId);
  }

  toggleLearnBookmark({ sectionId, label = '' }, nowIso = new Date().toISOString()) {
    const existing = this.db.prepare('SELECT id FROM learn_bookmarks WHERE section_id = ?').get(sectionId);
    if (existing) {
      this.db.prepare('DELETE FROM learn_bookmarks WHERE section_id = ?').run(sectionId);
      return { sectionId, bookmarked: false };
    }
    this.db.prepare('INSERT INTO learn_bookmarks (section_id, label, created_at) VALUES (?, ?, ?)')
      .run(sectionId, String(label || '').slice(0, 160), nowIso);
    return { sectionId, bookmarked: true, label: String(label || '').slice(0, 160) };
  }

  listLearnBookmarks() {
    return this.db.prepare('SELECT id, section_id, label, created_at FROM learn_bookmarks ORDER BY created_at DESC').all()
      .map((r) => ({ id: r.id, sectionId: r.section_id, label: r.label, createdAt: r.created_at }));
  }

  listLearnNotes() {
    return this.db.prepare('SELECT section_id, body, updated_at FROM learn_notes ORDER BY updated_at DESC').all()
      .map((r) => ({ sectionId: r.section_id, body: r.body, updatedAt: r.updated_at }));
  }

  saveLearnNote({ sectionId, body = '' }, nowIso = new Date().toISOString()) {
    const text = String(body || '');
    if (Buffer.byteLength(text, 'utf8') > 64 * 1024) {
      throw new Error('Personal margin note exceeds 64 KB limit.');
    }
    if (!text.trim()) {
      this.db.prepare('DELETE FROM learn_notes WHERE section_id = ?').run(sectionId);
      return { sectionId, body: '', updatedAt: nowIso };
    }
    this.db.prepare(`
      INSERT INTO learn_notes (section_id, body, updated_at) VALUES (?, ?, ?)
      ON CONFLICT(section_id) DO UPDATE SET body = excluded.body, updated_at = excluded.updated_at
    `).run(sectionId, text, nowIso);
    return { sectionId, body: text, updatedAt: nowIso };
  }

  saveLearnQuiz({ sectionId, questionKey, questionNo, result }, nowIso = new Date().toISOString()) {
    const rawKey = questionKey !== undefined && questionKey !== null && questionKey !== '' ? questionKey : questionNo;
    const key = String(rawKey ?? '').trim();
    if (!key || !/^[a-zA-Z0-9_-]{1,64}$/.test(key)) throw new Error('Invalid questionKey.');
    if (result !== 'got-it' && result !== 'missed') throw new Error('Quiz result must be "got-it" or "missed".');
    this.db.prepare(`
      INSERT INTO learn_quiz (section_id, question_no, result, answered_at) VALUES (?, ?, ?, ?)
      ON CONFLICT(section_id, question_no) DO UPDATE SET result = excluded.result, answered_at = excluded.answered_at
    `).run(sectionId, key, result, nowIso);
    return { sectionId, questionKey: key, questionNo: key, result, answeredAt: nowIso };
  }

  saveLearnChecklist({ level, targetId, ticked }, nowIso = new Date().toISOString()) {
    const lv = Number(level);
    if (!Number.isInteger(lv) || lv < 0 || lv > 8) throw new Error('Invalid checklist level (0..8).');
    this.db.prepare(`
      INSERT INTO learn_checklist (level, target_id, ticked, ticked_at) VALUES (?, ?, ?, ?)
      ON CONFLICT(level, target_id) DO UPDATE SET ticked = excluded.ticked, ticked_at = excluded.ticked_at
    `).run(lv, String(targetId), ticked ? 1 : 0, ticked ? nowIso : null);
    return { level: lv, targetId: String(targetId), ticked: Boolean(ticked) };
  }

  getLearnChecklistState(level) {
    const rows = this.db.prepare('SELECT target_id, ticked, ticked_at FROM learn_checklist WHERE level = ?').all(Number(level));
    return new Map(rows.map((r) => [r.target_id, Boolean(r.ticked)]));
  }

  getAllLearnChecklistCounts() {
    const rows = this.db.prepare('SELECT level, COUNT(*) AS c FROM learn_checklist WHERE ticked = 1 GROUP BY level').all();
    return Object.fromEntries(rows.map((r) => [String(r.level), r.c]));
  }

  recordLearnEvent({ kind, problemId = null, targetId = null, detail = '' }, nowIso = new Date().toISOString()) {
    this.db.prepare(
      'INSERT INTO learn_events (at, kind, problem_id, target_id, detail) VALUES (?, ?, ?, ?, ?)'
    ).run(nowIso, kind, problemId, targetId, String(detail || ''));
  }

  getLearnContinueReading(limit = 6) {
    return this.db.prepare(`
      SELECT section_id, last_opened_at, scroll_pct, read_marked
      FROM learn_reading
      ORDER BY last_opened_at DESC
      LIMIT ?
    `).all(limit).map((r) => ({
      sectionId: r.section_id,
      lastOpenedAt: r.last_opened_at,
      scrollPct: r.scroll_pct,
      read: Boolean(r.read_marked)
    }));
  }

  // ==================== STRICT BACKUP, PREVIEW & RESTORE (R01-01) ====================

  exportBackup(now = new Date().toISOString()) {
    const data = {};
    const counts = {};
    for (const t of [...V4_REQUIRED_TABLES, ...LADDER_TABLES, ...QUANT_TABLES]) {
      const rows = this.db.prepare(`SELECT * FROM ${t}`).all();
      data[t] = rows;
      counts[t] = rows.length;
    }
    this.setMeta('last_backup_at', now, now);
    return {
      schema: BACKUP_SCHEMA,
      appVersion: APP_VERSION,
      dbSchemaVersion: DB_SCHEMA_VERSION,
      exportedAt: now,
      counts,
      data
    };
  }

  /**
   * Strict backup validation (R01-01):
   * - Validates JSON, schema, dbSchemaVersion (2 or 3)
   * - Requires every table for that version to exist as an Array
   * - Requires counts[t] === data[t].length for every table (rejects missing table or count mismatch!)
   * - Validates row shape, column allowlist, required keys, and relational references
   * - Accepts valid empty tables ([]) when counts[t] === 0
   */
  previewRestore(rawInput) {
    let parsed;
    if (typeof rawInput === 'string') {
      try {
        parsed = JSON.parse(rawInput);
      } catch (err) {
        return { valid: false, error: `Corrupt backup JSON: ${err.message}` };
      }
    } else if (rawInput && typeof rawInput === 'object') {
      parsed = rawInput;
    } else {
      return { valid: false, error: 'Backup payload must be a JSON string or object.' };
    }

    if (parsed.schema !== BACKUP_SCHEMA) {
      return {
        valid: false,
        error: `Unsupported backup schema "${String(parsed.schema)}"; expected "${BACKUP_SCHEMA}".`
      };
    }
    if (typeof parsed.dbSchemaVersion !== 'number' || !Number.isInteger(parsed.dbSchemaVersion) || parsed.dbSchemaVersion < 2 || parsed.dbSchemaVersion > DB_SCHEMA_VERSION) {
      return {
        valid: false,
        error: `Unsupported backup database schema version "${String(parsed.dbSchemaVersion)}"; supported versions are 2..${DB_SCHEMA_VERSION}.`
      };
    }
    if (!parsed.data || typeof parsed.data !== 'object' || Array.isArray(parsed.data)) {
      return { valid: false, error: 'Backup is missing a valid "data" object.' };
    }
    if (!parsed.counts || typeof parsed.counts !== 'object' || Array.isArray(parsed.counts)) {
      return { valid: false, error: 'Backup is missing a valid "counts" manifest.' };
    }

    const requiredTables = parsed.dbSchemaVersion === 2
      ? V2_REQUIRED_TABLES
      : parsed.dbSchemaVersion === 3
        ? V3_REQUIRED_TABLES
        : V4_REQUIRED_TABLES;
    const ladderTables = LADDER_TABLES.filter((t) => t in parsed.data || t in parsed.counts);
    const quantTables = QUANT_TABLES.filter((t) => t in parsed.data || t in parsed.counts);
    for (const t of [...requiredTables, ...ladderTables, ...quantTables]) {
      if (!Object.prototype.hasOwnProperty.call(parsed.data, t) || !Array.isArray(parsed.data[t])) {
        return { valid: false, error: `Damaged backup: required table "data.${t}" is missing or not an array.` };
      }
      if (typeof parsed.counts[t] !== 'number' || parsed.counts[t] !== parsed.data[t].length) {
        return {
          valid: false,
          error: `Damaged backup: count mismatch for "${t}" (manifest says ${String(parsed.counts[t])}, data contains ${parsed.data[t].length}).`
        };
      }
      const allowedCols = new Set(BACKUP_TABLE_SCHEMAS[t]);
      for (let idx = 0; idx < parsed.data[t].length; idx++) {
        const row = parsed.data[t][idx];
        if (!row || typeof row !== 'object' || Array.isArray(row)) {
          return { valid: false, error: `Damaged backup: row ${idx} in "${t}" is not an object.` };
        }
        for (const col of Object.keys(row)) {
          if (!allowedCols.has(col)) {
            return { valid: false, error: `Damaged backup: unknown column "${col}" in table "${t}".` };
          }
        }
      }
    }

    if (parsed.data.profile.length !== 1 || parsed.data.profile[0].id !== 1) {
      return { valid: false, error: 'Damaged backup: "profile" must contain exactly one record with id = 1.' };
    }

    // Validate critical relational links and keys
    const attemptIds = new Set();
    for (const a of parsed.data.attempts) {
      if (!a.problem_id || !a.platform || !a.verdict || !a.created_at) {
        return { valid: false, error: 'Damaged backup: attempt row is missing required key (problem_id, platform, verdict, or created_at).' };
      }
      if (a.id !== undefined && a.id !== null) attemptIds.add(a.id);
    }
    const contestIds = new Set();
    for (const c of parsed.data.contests) {
      if (!c.id || !c.title || !c.kind) {
        return { valid: false, error: 'Damaged backup: contest row missing required key (id, title, or kind).' };
      }
      contestIds.add(c.id);
    }
    for (const a of parsed.data.attempts) {
      if (a.contest_id && !contestIds.has(a.contest_id)) {
        return { valid: false, error: `Damaged backup: attempt references missing contest_id "${a.contest_id}".` };
      }
    }
    for (const r of parsed.data.reviews) {
      if (!r.problem_id || !r.due_date || !r.schedule_type) {
        return { valid: false, error: 'Damaged backup: review row missing required key (problem_id, due_date, or schedule_type).' };
      }
      if (r.source_attempt_id && attemptIds.size > 0 && !attemptIds.has(r.source_attempt_id)) {
        return { valid: false, error: `Damaged backup: review references missing source_attempt_id ${r.source_attempt_id}.` };
      }
    }

    const currentCounts = {
      attempts: this.db.prepare('SELECT COUNT(*) AS c FROM attempts').get().c,
      module_progress: this.db.prepare('SELECT COUNT(*) AS c FROM module_progress').get().c,
      reviews: this.db.prepare('SELECT COUNT(*) AS c FROM reviews').get().c,
      contests: this.db.prepare('SELECT COUNT(*) AS c FROM contests').get().c,
      judge_imports: this.db.prepare('SELECT COUNT(*) AS c FROM judge_imports').get().c,
      official_ratings: this.db.prepare('SELECT COUNT(*) AS c FROM official_ratings').get().c
    };

    const incomingCounts = {
      attempts: parsed.data.attempts.length,
      module_progress: parsed.data.module_progress.length,
      reviews: parsed.data.reviews.length,
      contests: parsed.data.contests.length,
      judge_imports: parsed.data.judge_imports.length,
      official_ratings: parsed.data.official_ratings.length
    };

    return {
      valid: true,
      exportedAt: parsed.exportedAt,
      appVersion: parsed.appVersion,
      dbSchemaVersion: parsed.dbSchemaVersion,
      incomingProfileName: parsed.data.profile[0].display_name || 'Learner',
      currentCounts,
      incomingCounts
    };
  }

  restoreBackup(rawInput, now = new Date().toISOString()) {
    const preview = this.previewRestore(rawInput);
    if (!preview.valid) {
      throw new Error(preview.error);
    }
    const parsed = typeof rawInput === 'string' ? JSON.parse(rawInput) : rawInput;

    // Automatic pre-restore recovery snapshot BEFORE mutating live DB
    const recoveryStamp = now.replace(/[:.]/g, '-');
    const recoveryFile = path.join(this.backupDir, `pre-restore-${recoveryStamp}.json`);
    const snapshot = this.exportBackup(now);
    writeFileSync(recoveryFile, JSON.stringify(snapshot, null, 2), 'utf8');

    this.db.exec('BEGIN IMMEDIATE');
    try {
      // A backup without Ladder or Quant tables leaves that progress alone.
      const optTables = [...LADDER_TABLES, ...QUANT_TABLES].filter((name) => name in parsed.data);
      for (const t of [...V4_REQUIRED_TABLES, ...optTables]) {
        this.db.exec(`DELETE FROM ${t}`);
        const rows = Array.isArray(parsed.data[t]) ? parsed.data[t] : [];
        for (const row of rows) {
          const cols = Object.keys(row);
          if (cols.length === 0) continue;
          const placeholders = cols.map(() => '?').join(', ');
          const sql = `INSERT INTO ${t} (${cols.join(', ')}) VALUES (${placeholders})`;
          this.db.prepare(sql).run(...cols.map((c) => row[c]));
        }
      }
      this.setMeta('last_restore_at', now, now);
      this.setMeta('last_recovery_copy', recoveryFile, now);
      this.db.exec('COMMIT');
    } catch (err) {
      this.db.exec('ROLLBACK');
      throw new Error(`Restore failed and rolled back cleanly; previous profile is intact. Recovery copy at ${recoveryFile}. Details: ${err.message}`);
    }

    return {
      restored: true,
      recoveryFile,
      preview
    };
  }

  // ==================== LEGACY PROTOTYPE MIGRATION (R01-14) ====================

  /**
   * Detect and preview legacy prototype exports BEFORE modifying the database.
   * Supports:
   *  1. Summit 1 prototype format: { version: 1, log: { s1068: { solved, notes, due, ... } }, events: [...] }
   *  2. Simple export format: { solved: [...], notes: { ... } }
   * Refuses unrecognized shapes cleanly (never claims success with 0 imported records).
   */
  previewLegacyBrowserStorage(legacyRaw, catalog) {
    let parsed;
    try {
      parsed = typeof legacyRaw === 'string' ? JSON.parse(legacyRaw) : legacyRaw;
    } catch (err) {
      return { valid: false, error: `Invalid legacy JSON: ${err.message}` };
    }
    if (!parsed || typeof parsed !== 'object' || Array.isArray(parsed)) {
      return { valid: false, error: 'Legacy migration payload must be a JSON object.' };
    }

    const normalizeLegacyId = (rawId) => {
      const s = String(rawId || '').trim();
      if (!s) return null;
      if (catalog.hasProblem(s)) return s;
      if (s.startsWith('s') && catalog.hasProblem(`CSES:${s.slice(1)}`)) return `CSES:${s.slice(1)}`;
      if (s.startsWith('a') && catalog.hasProblem(`AtCoder:${s.slice(1)}`)) return `AtCoder:${s.slice(1)}`;
      if (s.startsWith('c') && catalog.hasProblem(`Codeforces:${s.slice(1)}`)) return `Codeforces:${s.slice(1)}`;
      if (/^\d+$/.test(s) && catalog.hasProblem(`CSES:${s}`)) return `CSES:${s}`;
      return null;
    };

    const isSummit1 = (parsed.log && typeof parsed.log === 'object' && !Array.isArray(parsed.log))
      || (parsed.version === 1 && (parsed.log || parsed.events || parsed.lessons));
    const isSimple = Array.isArray(parsed.solved) || Array.isArray(parsed.acceptedIds);

    if (!isSummit1 && !isSimple) {
      return {
        valid: false,
        error: 'Unrecognized legacy format. Expected Summit 1 prototype export (with "log" object) or simple export (with "solved" array).'
      };
    }

    const format = isSummit1 ? 'summit1' : 'simple_solved_list';
    const mappedSolves = [];
    const mappedNotes = [];
    const mappedDueReviews = [];
    const unknownIds = [];
    const unsupportedFields = [];

    if (isSummit1) {
      for (const k of ['mock', 'rounds', 'timer', 'lessons']) {
        if (parsed[k] !== undefined && parsed[k] !== null && (Array.isArray(parsed[k]) ? parsed[k].length > 0 : Object.keys(parsed[k]).length > 0)) {
          unsupportedFields.push(k);
        }
      }
      for (const [rawId, entry] of Object.entries(parsed.log || {})) {
        const canonical = normalizeLegacyId(rawId);
        if (!canonical) {
          unknownIds.push(rawId);
          continue;
        }
        if (entry && typeof entry === 'object') {
          if (entry.solved) mappedSolves.push({ canonical, rawId, mode: entry.mode || 'unknown' });
          if (typeof entry.notes === 'string' && entry.notes.trim()) {
            mappedNotes.push({ canonical, rawId, notes: entry.notes.trim() });
          }
          if (typeof entry.due === 'string' && /^\d{4}-\d{2}-\d{2}$/.test(entry.due)) {
            mappedDueReviews.push({ canonical, dueDate: entry.due });
          }
        }
      }
    } else {
      const solvedList = Array.isArray(parsed.solved) ? parsed.solved : parsed.acceptedIds;
      for (const rawId of solvedList) {
        const canonical = normalizeLegacyId(rawId);
        if (!canonical) unknownIds.push(String(rawId));
        else mappedSolves.push({ canonical, rawId: String(rawId), mode: 'unknown' });
      }
      for (const [rawId, noteText] of Object.entries(parsed.notes || {})) {
        if (typeof noteText !== 'string' || !noteText.trim()) continue;
        const canonical = normalizeLegacyId(rawId);
        if (!canonical) unknownIds.push(rawId);
        else mappedNotes.push({ canonical, rawId, notes: noteText.trim() });
      }
    }

    return {
      valid: true,
      format,
      mappedSolves,
      mappedNotes,
      mappedDueReviews,
      unknownIds,
      unsupportedFields,
      summary: {
        solvesCount: mappedSolves.length,
        notesCount: mappedNotes.length,
        dueReviewsCount: mappedDueReviews.length,
        unknownCount: unknownIds.length
      }
    };
  }

  importLegacyBrowserStorage(legacyRaw, catalog, now = new Date().toISOString()) {
    const preview = this.previewLegacyBrowserStorage(legacyRaw, catalog);
    if (!preview.valid) {
      throw new Error(preview.error);
    }

    const recoveryStamp = now.replace(/[:.]/g, '-');
    const recoveryFile = path.join(this.backupDir, `pre-migration-${recoveryStamp}.json`);
    writeFileSync(recoveryFile, JSON.stringify(this.exportBackup(now), null, 2), 'utf8');

    // Also preserve the raw original legacy export beside the backup for recoverability!
    const rawArchiveFile = path.join(this.backupDir, `legacy-source-${recoveryStamp}.json`);
    writeFileSync(rawArchiveFile, typeof legacyRaw === 'string' ? legacyRaw : JSON.stringify(legacyRaw, null, 2), 'utf8');

    let importedSolves = 0;
    let duplicateSolvesSkipped = 0;
    let importedNotes = 0;
    let importedDueReviews = 0;

    this.db.exec('BEGIN IMMEDIATE');
    try {
      for (const item of preview.mappedSolves) {
        const prob = catalog.getProblem(item.canonical);
        const res = this.db.prepare(
          `INSERT OR IGNORE INTO judge_imports
           (platform, problem_id, external_submission_id, verdict, submitted_at, imported_at, raw_json)
           VALUES (?, ?, ?, 'AC', ?, ?, ?)`
        ).run(prob.platform, item.canonical, `legacy:${preview.format}:${item.canonical}`, now, now, JSON.stringify(item));
        if (res.changes > 0) importedSolves++;
        else duplicateSolvesSkipped++;

        this.db.prepare(
          `INSERT OR IGNORE INTO problem_exposure (problem_id, exposed_reason, exposed_at, source_detail, highest_assistance)
           VALUES (?, 'imported', ?, ?, 'none')`
        ).run(item.canonical, now, `Legacy ${preview.format} migration`);
      }

      for (const noteItem of preview.mappedNotes) {
        const prob = catalog.getProblem(noteItem.canonical);
        const extId = `legacy-note:${preview.format}:${noteItem.canonical}`;
        const dup = this.db.prepare('SELECT id FROM attempts WHERE external_submission_id = ? LIMIT 1').get(extId);
        if (dup) continue;
        this.db.prepare(
          `INSERT INTO attempts (problem_id, platform, started_at, finished_at, duration_sec, verdict, assistance_level, verification_source, is_fresh, is_timed, is_independent, notes, external_submission_id, created_at)
           VALUES (?, ?, ?, ?, 0, 'Note', 'none', 'imported_judge', 0, 0, 0, ?, ?, ?)`
        ).run(noteItem.canonical, prob.platform, now, now, noteItem.notes, extId, now);
        importedNotes++;
      }

      for (const rev of preview.mappedDueReviews) {
        const prob = catalog.getProblem(rev.canonical);
        const exists = this.db.prepare(
          `SELECT id FROM reviews WHERE problem_id = ? AND status = 'pending' AND due_date = ? LIMIT 1`
        ).get(rev.canonical, rev.dueDate);
        if (exists) continue;
        this.db.prepare(
          `INSERT INTO reviews (problem_id, module_id, schedule_type, interval_index, interval_days, due_date, anchor_date, status, reconstruct_prompt, created_at)
           VALUES (?, ?, 'assisted', 0, 1, ?, ?, 'pending', ?, ?)`
        ).run(rev.canonical, prob.home || null, rev.dueDate, now.slice(0, 10), `Migrated review due ${rev.dueDate} for ${rev.canonical}.`, now);
        importedDueReviews++;
      }

      this.logAudit('migration', preview.format, 'import', {
        importedSolves, duplicateSolvesSkipped, importedNotes, importedDueReviews,
        skippedUnknown: preview.unknownIds.length, unsupportedFields: preview.unsupportedFields
      }, now);
      this.db.exec('COMMIT');
    } catch (err) {
      this.db.exec('ROLLBACK');
      throw err;
    }

    return {
      migrated: true,
      format: preview.format,
      recoveryFile,
      rawArchiveFile,
      importedSolves,
      duplicateSolvesSkipped,
      importedNotes,
      importedDueReviews,
      skippedUnknown: preview.unknownIds.length,
      unknownIds: preview.unknownIds,
      unsupportedFields: preview.unsupportedFields
    };
  }

  exportMarkdownNotes(catalog, now = new Date().toISOString()) {
    const profile = this.getProfile();
    const attempts = this.db.prepare('SELECT * FROM attempts ORDER BY created_at DESC').all();
    const modules = this.db.prepare('SELECT * FROM module_progress ORDER BY module_id').all();
    const reviews = this.db.prepare('SELECT * FROM reviews ORDER BY due_date').all();

    const lines = [
      `# Summit 2.0 · Learner Notebook & Progress Export`,
      `Exported: ${now}`,
      `Learner: ${profile.display_name} · Language: ${profile.language} · Practice Band: CF ${profile.practice_band} · Stage: ${profile.stage_override || profile.starting_stage}`,
      '',
      `## Module Progress (${modules.length} touched)`,
      ''
    ];
    for (const m of modules) {
      const meta = catalog.modulesById.get(m.module_id);
      lines.push(`- **${m.module_id} · ${meta?.title || ''}**: ${m.status} (exam: ${m.exam_score ?? 'ungraded'}/10, highest hint: ${m.highest_hint_level})`);
      if (m.notes) lines.push(`  - Notes: ${m.notes.replace(/\r?\n/g, ' ')}`);
    }

    lines.push('', `## Attempts & Problem Notes (${attempts.length} records)`, '');
    for (const a of attempts) {
      const p = catalog.getProblem(a.problem_id);
      const flags = [
        a.verdict,
        a.is_independent ? 'independent' : (a.assistance_level !== 'none' ? `assisted:${a.assistance_level}` : 'unverified'),
        a.is_fresh ? 'fresh' : 'repeat',
        a.is_upsolve ? 'upsolve' : null
      ].filter(Boolean).join(', ');
      lines.push(`### ${a.problem_id} · ${p?.title || ''} (${a.created_at})`);
      lines.push(`- Status: ${flags} · Duration: ${Math.round((a.duration_sec || 0) / 60)}m`);
      if (a.failed_hypothesis) lines.push(`- Failed hypothesis: ${a.failed_hypothesis}`);
      if (a.proof_summary) lines.push(`- Proof / Invariant: ${a.proof_summary}`);
      if (a.error_cause) lines.push(`- Error cause: ${a.error_cause}${a.correction ? ` -> ${a.correction}` : ''}`);
      if (a.notes) lines.push(`- Notes: ${a.notes}`);
      lines.push('');
    }

    lines.push(`## Scheduled Reviews (${reviews.length})`, '');
    for (const r of reviews) {
      lines.push(`- [${r.status}] ${r.due_date} · ${r.problem_id} (${r.schedule_type}, +${r.interval_days}d)`);
    }

    return lines.join('\n');
  }
}

export function safeJsonParse(text, fallback) {
  try {
    return JSON.parse(text);
  } catch {
    return fallback;
  }
}
