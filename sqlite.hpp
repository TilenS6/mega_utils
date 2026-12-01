#pragma once

#include <sqlite3.h>
#include <cstdint>
#include <iostream>
#include <string>
#include <mutex>

using namespace std;

class SQLite {
   public:
    class Statement {
        sqlite3* db_ = nullptr;
        sqlite3_stmt* stmt_ = nullptr;

       public:
        Statement() = default;
        Statement(const Statement&) = delete;
        Statement(sqlite3* db, sqlite3_stmt* stmt) noexcept : db_(db), stmt_(stmt) {}

        ~Statement() { finalize(); }
        Statement(Statement&& other) noexcept;
        Statement& operator=(const Statement&) = delete;
        Statement& operator=(Statement&& other) noexcept;

        void finalize() noexcept;

        // Resets bindings and execution state so the statement can be reused.
        bool reset(bool clear_bindings = true) noexcept;
        bool bindInt64(int index, int64_t value) noexcept;
        bool bindText(int index, const string& value) noexcept;
        bool bindNull(int index) noexcept;

        // For INSERT / UPDATE / DELETE / DDL statements expecting completion without rows.
        bool execute() noexcept;

        // Low-level step for SELECT queries (returns SQLITE_ROW, SQLITE_DONE, or error code).
        int step() noexcept;

        int64_t columnInt64(int col) const noexcept;

        string columnText(int col) const;

        sqlite3_stmt* raw() const noexcept { return stmt_; }
        explicit operator bool() const noexcept { return stmt_ != nullptr; }
    };

    // RAII transaction guard so early returns or exceptions never leave an open transaction.
    class Transaction {
        SQLite& db_;
        lock_guard<mutex>& db_lock_;
        bool active_ = false;
        bool committed_ = false;

       public:
        Transaction(const Transaction&) = delete;
        Transaction(SQLite& db, std::lock_guard<std::mutex>& db_lock);
        ~Transaction();

        Transaction& operator=(const Transaction&) = delete;

        bool ok() const noexcept { return active_; }

        bool commit();
    };

   private:
    sqlite3* db_ = nullptr;

    bool applyConnectionPragmas(int busy_timeout_ms) const;

   public:
    SQLite() = default;
    SQLite(const SQLite&) = delete;
    SQLite(SQLite&& other) noexcept : db_(other.db_) {
        other.db_ = nullptr;
    }
    ~SQLite() { close(); }

    SQLite& operator=(const SQLite&) = delete;
    SQLite& operator=(SQLite&& other) noexcept;
    explicit operator bool() const noexcept { return db_ != nullptr; }

    bool init(const string& path, const string& schema_sql = "", int busy_timeout_ms = 5000, bool enable_wal = true);

    Statement prepare(const string& sql) const;
    bool exec(const string& sql) const;

    int changes() const noexcept;
    const char* lastError() const noexcept;

    void close() noexcept;
    sqlite3* handle() const noexcept { return db_; }
};

#include "sqlite.cpp"