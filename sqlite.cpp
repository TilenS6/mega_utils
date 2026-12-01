#include "sqlite.hpp"

SQLite::Statement& SQLite::Statement::operator=(Statement&& other) noexcept {
    if (this != &other) {
        finalize();
        db_ = other.db_;
        stmt_ = other.stmt_;
        other.db_ = nullptr;
        other.stmt_ = nullptr;
    }
    return *this;
}

void SQLite::Statement::finalize() noexcept {
    if (stmt_) {
        sqlite3_finalize(stmt_);
        stmt_ = nullptr;
    }
    db_ = nullptr;
}

// Resets bindings and execution state so the statement can be reused.
bool SQLite::Statement::reset(bool clear_bindings) noexcept {
    if (!stmt_) return false;
    if (sqlite3_reset(stmt_) != SQLITE_OK) return false;
    if (clear_bindings && sqlite3_clear_bindings(stmt_) != SQLITE_OK) return false;
    return true;
}

bool SQLite::Statement::bindInt64(int index, int64_t value) noexcept {
    if (!stmt_) return false;
    return sqlite3_bind_int64(stmt_, index, value) == SQLITE_OK;
}

bool SQLite::Statement::bindText(int index, const string& value) noexcept {
    if (!stmt_) return false;
    return sqlite3_bind_text(stmt_, index, value.c_str(),
                             static_cast<int>(value.size()),
                             SQLITE_TRANSIENT) == SQLITE_OK;
}

bool SQLite::Statement::bindNull(int index) noexcept {
    if (!stmt_) return false;
    return sqlite3_bind_null(stmt_, index) == SQLITE_OK;
}

// For INSERT / UPDATE / DELETE / DDL statements expecting completion without rows.
bool SQLite::Statement::execute() noexcept {
    if (!stmt_) return false;
    const int rc = sqlite3_step(stmt_);
    if (rc != SQLITE_DONE) {
        cerr << "SQLite step failed: "
             << (db_ ? sqlite3_errmsg(db_) : "unknown error") << '\n';
        return false;
    }
    return true;
}

// Low-level step for SELECT queries (returns SQLITE_ROW, SQLITE_DONE, or error code).
int SQLite::Statement::step() noexcept {
    if (!stmt_) return SQLITE_ERROR;
    return sqlite3_step(stmt_);
}

int64_t SQLite::Statement::columnInt64(int col) const noexcept {
    return sqlite3_column_int64(stmt_, col);
}

string SQLite::Statement::columnText(int col) const {
    const auto* txt = reinterpret_cast<const char*>(sqlite3_column_text(stmt_, col));
    const int bytes = sqlite3_column_bytes(stmt_, col);
    if (!txt || bytes <= 0) return {};
    return string(txt, static_cast<size_t>(bytes));
}

// -------- Transaction --------

SQLite::Transaction::Transaction(SQLite& db, std::lock_guard<std::mutex>& db_lock)
    : db_(db), db_lock_(db_lock) {
    active_ = db_.exec("BEGIN IMMEDIATE;");
}

SQLite::Transaction::~Transaction() {
    if (active_ && !committed_) {
        db_.exec("ROLLBACK;");
    }
}

bool SQLite::Transaction::commit() {
    if (!active_) return false;
    if (!db_.exec("COMMIT;")) return false;
    committed_ = true;
    active_ = false;
    return true;
}

SQLite& SQLite::operator=(SQLite&& other) noexcept {
    if (this != &other) {
        close();
        db_ = other.db_;
        other.db_ = nullptr;
    }
    return *this;
}

bool SQLite::init(const string& path, const string& schema_sql, int busy_timeout_ms, bool enable_wal) {
    close();

    if (sqlite3_open(path.c_str(), &db_) != SQLITE_OK) {
        cerr << "Failed to open SQLite DB '" << path << "': "
             << (db_ ? sqlite3_errmsg(db_) : "out of memory") << '\n';
        close();
        return false;
    }

    if (!applyConnectionPragmas(busy_timeout_ms)) {
        close();
        return false;
    }

    if (enable_wal) {
        if (!exec("PRAGMA journal_mode=WAL;") || !exec("PRAGMA synchronous=NORMAL;")) {
            close();
            return false;
        }
    }

    if (!schema_sql.empty() && !exec(schema_sql)) {
        close();
        return false;
    }

    return true;
}

SQLite::Statement SQLite::prepare(const string& sql) const {
    if (!db_) return {};
    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK) {
        cerr << "SQLite prepare failed: " << sqlite3_errmsg(db_) << '\n';
        return {};
    }
    return Statement(db_, raw_stmt);
}

bool SQLite::exec(const string& sql) const {
    if (!db_) return false;
    char* err_msg = nullptr;
    const int rc = sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        cerr << "SQLite exec error: "
             << (err_msg ? err_msg : sqlite3_errmsg(db_)) << '\n';
        sqlite3_free(err_msg);
        return false;
    }
    return true;
}

int SQLite::changes() const noexcept {
    return db_ ? sqlite3_changes(db_) : 0;
}

const char* SQLite::lastError() const noexcept {
    return db_ ? sqlite3_errmsg(db_) : "database not open";
}

void SQLite::close() noexcept {
    if (db_) {
        sqlite3_close_v2(db_);
        db_ = nullptr;
    }
}

bool SQLite::applyConnectionPragmas(int busy_timeout_ms) const {
    sqlite3_busy_timeout(db_, busy_timeout_ms);
    return exec("PRAGMA foreign_keys=ON;") &&
           exec("PRAGMA temp_store=MEMORY;");
}
