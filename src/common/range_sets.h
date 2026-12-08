// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <memory>

#include <boost/container/small_vector.hpp>

#include "common/common_types.h"

namespace Common {

template <typename AddressType>
class RangeSet {
public:
    RangeSet();
    ~RangeSet();

    RangeSet(RangeSet const&) = delete;
    RangeSet& operator=(RangeSet const&) = delete;

    RangeSet(RangeSet&& other);
    RangeSet& operator=(RangeSet&& other);

    void Add(AddressType base_address, size_t size);
    void Subtract(AddressType base_address, size_t size);
    void Clear();
    bool Empty() const;

    /// Counts the calls that can remove ranges (Subtract, Clear, being moved from): while it is
    /// unchanged, ranges added before are still in the set.
    u64 Removals() const {
        return m_removals;
    }

    /// Whether any range overlaps [base_address, base_address + size): one lookup.
    bool Intersects(AddressType base_address, size_t size) const;

    template <typename Func>
    void ForEach(Func&& func) const;

    template <typename Func>
    void ForEachInRange(AddressType device_addr, size_t size, Func&& func) const;

private:
    struct Range {
        AddressType lower;
        AddressType upper;
    };
    using Storage = boost::container::small_vector<Range, 4>;
    using Iterator = typename Storage::iterator;
    using ConstIterator = typename Storage::const_iterator;

    ConstIterator FirstEndingAfter(AddressType address) const;

    Storage m_ranges;
    u64 m_removals{};
};

template <typename AddressType>
class OverlapRangeSet {
public:
    OverlapRangeSet();
    ~OverlapRangeSet();

    OverlapRangeSet(OverlapRangeSet const&) = delete;
    OverlapRangeSet& operator=(OverlapRangeSet const&) = delete;

    OverlapRangeSet(OverlapRangeSet&& other);
    OverlapRangeSet& operator=(OverlapRangeSet&& other);

    void Add(AddressType base_address, size_t size);
    void Subtract(AddressType base_address, size_t size);

    template <typename Func>
    void Subtract(AddressType base_address, size_t size, Func&& on_delete);

    void DeleteAll(AddressType base_address, size_t size);
    void Clear();
    bool Empty() const;

    template <typename Func>
    void ForEach(Func&& func) const;

    template <typename Func>
    void ForEachInRange(AddressType device_addr, size_t size, Func&& func) const;

private:
    struct OverlapRangeSetImpl;
    std::unique_ptr<OverlapRangeSetImpl> m_impl;
};

} // namespace Common
