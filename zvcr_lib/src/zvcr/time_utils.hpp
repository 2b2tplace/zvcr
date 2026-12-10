#pragma once

#include <ranges>
#include <cmath>
#include <ctime>

namespace zvcr {

    template<std::ranges::input_range TimestampSource, typename TimestampMapFn>
    auto findNearestTimestamp(TimestampSource &&source, const TimestampMapFn &fn,
                              const time_t compareToTimestamp) -> result::Option<time_t> {
        result::Option<time_t> closest;
        time_t minDistance{};

        for (auto &&candidate : source) {
            const time_t candidateTimestamp = fn(candidate);
            const auto distance = std::abs(candidateTimestamp - compareToTimestamp);

            if (!closest || distance < minDistance || (distance == minDistance && candidateTimestamp < *closest)) {
                minDistance = distance;
                closest = candidateTimestamp;
            }
        }
        return closest;
    }

    template<std::ranges::input_range TimestampSource>
    auto findNearestTimestamp(TimestampSource &&source, const time_t compareToTimestamp) -> result::Option<time_t> {
        return findNearestTimestamp(
            std::forward<TimestampSource>(source),
            [](const auto &snapshot) {
                return snapshot.timestamp;
            },
            compareToTimestamp
        );
    }

}
