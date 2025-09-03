
// Event / EventT
// Minimal observer pattern for change notifications.
// Notes:
// - Invocation order of listeners is the registration order.
// - Not thread-safe; protect with external synchronization if used across threads.
#pragma once
#include <functional>
#include <memory>
#include <vector>

class Event {
public:
  void connect(const std::function<void()> &listener) {
    listeners.push_back(listener);
  }
  void fire() const {
    for (const auto &l : listeners)
      l();
  }

private:
  std::vector<std::function<void()>> listeners;
};

// Generic event with a single payload argument (copyable reference).
// Example: EventT<PropertyChanged> onChanged;
template <class T> class EventT {
public:
  using Listener = std::function<void(const T &)>;
  struct Slot {
    bool active;
    Listener listener;
  };

  class Connection {
  public:
    Connection() = default;
    void disconnect() {
      auto s = slots.lock();
      if (!s)
        return;
      if (index < s->size())
        (*s)[index].active = false;
      index = invalidIndex();
    }
    bool connected() const {
      auto s = slots.lock();
      return s && index < s->size() && (*s)[index].active;
    }

  private:
    friend class EventT<T>;
    static size_t invalidIndex() { return static_cast<size_t>(-1); }
    Connection(std::shared_ptr<std::vector<Slot>> s, size_t i)
        : slots(std::move(s)), index(i) {}
    std::weak_ptr<std::vector<Slot>> slots;
    size_t index = invalidIndex();
  };

  class ScopedConnection {
  public:
    ScopedConnection() = default;
    explicit ScopedConnection(Connection c) : conn(std::move(c)) {}
    ScopedConnection(ScopedConnection &&) noexcept = default;
    ScopedConnection &operator=(ScopedConnection &&) noexcept = default;
    ScopedConnection(const ScopedConnection &) = delete;
    ScopedConnection &operator=(const ScopedConnection &) = delete;
    ~ScopedConnection() { disconnect(); }
    void disconnect() {
      if (conn.connected())
        conn.disconnect();
    }

  private:
    Connection conn;
  };

  // Connect returns a handle; callers may ignore it when not needed.
  Connection connect(Listener listener) {
    ensureSlots();
    slots_->push_back(Slot{true, std::move(listener)});
    return Connection{slots_, slots_->size() - 1};
  }
  // RAII convenience connector.
  ScopedConnection connectScoped(Listener listener) {
    return ScopedConnection(connect(std::move(listener)));
  }
  void fire(const T &value) const {
    if (!slots_)
      return;
    auto &vec = *slots_;
    for (size_t i = 0; i < vec.size(); ++i) {
      if (vec[i].active)
        vec[i].listener(value);
    }
  }

private:
  void ensureSlots() {
    if (!slots_)
      slots_ = std::make_shared<std::vector<Slot>>();
  }
  std::shared_ptr<std::vector<Slot>> slots_;
};
