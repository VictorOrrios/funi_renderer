#pragma once

#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

class RangeAllocator {
public:
  struct Block {
    uint32_t offset;
    uint32_t size;
  };

  std::optional<uint32_t> allocate(uint32_t size) {
    if (size == 0)
      return 0u;

    uint32_t offset;

    if (tryAllocate(size, offset))
      return offset;

    if (!grow(size))
      return std::nullopt;

    if (tryAllocate(size, offset))
      return offset;

    return std::nullopt;
  }

  void release(uint32_t offset, uint32_t size) {
    if (size == 0)
      return;

    if (offset > m_capacity || size > m_capacity - offset)
      return;

    insertFreeBlock({offset, size});
  }

  void clear() {
    m_capacity = 0;
    m_freeBlocks.clear();
  }

  uint32_t getCapacity() const { return m_capacity; }

private:
  bool tryAllocate(uint32_t size, uint32_t &offset) {
    for (auto it = m_freeBlocks.begin(); it != m_freeBlocks.end(); it++) {
      if (it->size < size)
        continue;

      offset = it->offset;

      it->offset += size;
      it->size -= size;

      if (it->size == 0)
        m_freeBlocks.erase(it);

      return true;
    }

    return false;
  }

  bool grow(uint32_t requiredSize) {
    constexpr uint64_t MAX_CAPACITY = std::numeric_limits<uint32_t>::max();

    const uint64_t oldCapacity = m_capacity;

    const uint64_t newCapacity =
        std::max(oldCapacity == 0 ? uint64_t(256) : oldCapacity * 2,
                 oldCapacity + requiredSize);

    if (newCapacity > MAX_CAPACITY)
      return false;

    const uint32_t growth = static_cast<uint32_t>(newCapacity - oldCapacity);

    insertFreeBlock({m_capacity, growth});

    m_capacity = static_cast<uint32_t>(newCapacity);

    return true;
  }

  void insertFreeBlock(Block block) {
    auto it = std::lower_bound(
        m_freeBlocks.begin(), m_freeBlocks.end(), block.offset,
        [](const Block &a, uint32_t offset) { return a.offset < offset; });

    m_freeBlocks.insert(it, block);

    // Merge adjacent free blocks.
    for (size_t i = 0; i + 1 < m_freeBlocks.size();) {
      Block &current = m_freeBlocks[i];
      const Block &next = m_freeBlocks[i + 1];

      if (uint64_t(current.offset) + current.size >= next.offset) {
        const uint64_t end = std::max(uint64_t(current.offset) + current.size,
                                      uint64_t(next.offset) + next.size);

        current.size = static_cast<uint32_t>(end - current.offset);

        m_freeBlocks.erase(m_freeBlocks.begin() + i + 1);
      } else {
        i++;
      }
    }
  }

private:
  uint32_t m_capacity = 0;
  std::vector<Block> m_freeBlocks;
};
