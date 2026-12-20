// Run from the repository root with a host C++11 compiler.
#include "../../lib/KALMAN/kalman.h"
#include <cassert>
#include <cmath>

static KalmanFilter bootFilter;

static void check(KalmanFilter& filter) {
    filter.setMeasurementNoise(20.0f);
    filter.setProcessNoise(0.004f);
    assert(filter.filter(140, 0) == 140.0f);
    const float second = filter.filter(160, 0);
    assert(second > 140.0f && second < 160.0f);
    assert(std::isfinite(filter.lastMeasurement()));
}

int main() {
    check(bootFilter);
    KalmanFilter local;
    check(local);
    local = KalmanFilter();
    check(local);
}
