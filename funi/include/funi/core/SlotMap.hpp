#pragma once

#include <cassert>
#include <funi/core/Handle.hpp>
#include <optional>
#include <utility>
#include <vector>

template <typename T> class SlotMap {
public:
  struct Slot {
    std::optional<T> object;
    uint32_t generation = 0;
    bool occupied = false;
  };

public:
  SlotMap() = default;

  template <typename... Args> Handle<T> emplace(Args &&...args) {
    uint32_t index;

    if (!m_freeSlots.empty()) {
      index = m_freeSlots.back();
      m_freeSlots.pop_back();
    } else {
      index = static_cast<uint32_t>(m_slots.size());
      m_slots.emplace_back();
    }

    Slot &slot = m_slots[index];
    slot.object.emplace(std::forward<Args>(args)...);
    slot.occupied = true;

    return {index, slot.generation};
  }

  void destroy(Handle<T> handle) {
    if (m_slots.size() <= handle.index || !m_slots[handle.index].occupied)
      return;
    Slot &slot = m_slots[handle.index];
    slot.object.reset();
    slot.occupied = false;
    slot.generation++;
    m_freeSlots.push_back(handle.index);
  }

  bool valid(const Handle<T> handle) const {
    return handle.index < m_slots.size() && m_slots[handle.index].occupied &&
           m_slots[handle.index].generation == handle.generation;
  }

  const Slot &getSlot(const uint32_t index) const {
    assert(index < m_slots.size());
    return m_slots[index];
  }

  T &get(const Handle<T> handle) {
    assert(valid(handle));
    return *m_slots[handle.index].object;
  }

  const T &get(const Handle<T> handle) const {
    assert(valid(handle));
    return *m_slots[handle.index].object;
  }

  void clear() {
    m_slots.clear();
    m_freeSlots.clear();
  }

  size_t size() const { return m_slots.size() - m_freeSlots.size(); }

  template <typename Func> void forEach(Func &&func) {
    for (Slot &slot : m_slots) {
      if (slot.occupied)
        func(*slot.object);
    }
  }

private:
  std::vector<Slot> m_slots;
  std::vector<uint32_t> m_freeSlots;
};
