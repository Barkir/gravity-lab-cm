#include "engine/physics.hpp"

#include <SFML/Graphics/Color.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <iostream>
#include <memory>
#include <random>
#include <utility>
#include <vector>

using namespace PHYSICALGOVNO;
using namespace HUIENGINE;

namespace {

constexpr double G  = 1.0;
constexpr double PI = 3.14159265358979323846;

// ---------------------------------------------------------------------------
// energy:  E = sum ½ m v²  −  sum_{i<j} G m_i m_j / r_ij
// ---------------------------------------------------------------------------
double total_energy(const std::vector<CircleParticle>& p) {
    double ke = 0.0, pe = 0.0;
    const std::size_t n = p.size();
    for (std::size_t i = 0; i < n; ++i) {
        const double v = p[i].getSpeed().getLength();
        const double m = p[i].getMass();
        ke += 0.5 * m * v * v;
        for (std::size_t j = i + 1; j < n; ++j) {
            const Vector d = p[j].getPos() - p[i].getPos();
            const double r = d.getLength();
            if (r > 0.0)
                pe -= G * m * p[j].getMass() / r;
        }
    }
    return ke + pe;
}

// ---------------------------------------------------------------------------
// scenario A: two equal masses in a circular orbit around their COM
// ---------------------------------------------------------------------------
double circular_omega(const CircleParticle& one, const CircleParticle& two) {
    const double separation = (one.getPos() - two.getPos()).getLength();
    return std::sqrt(G * (one.getMass() + two.getMass()) /
                     (separation * separation * separation));
}

std::vector<CircleParticle> make_two_body() {
    // Keep the separation comfortably above the engine's gravity cutoff of 1.
    constexpr double radius = 1.0;
    CircleParticle one(Vector(-radius, 0.0), Vector(0, 0), 0.05);
    CircleParticle two(Vector( radius, 0.0), Vector(0, 0), 0.05);
    const double speed = circular_omega(one, two) * radius;
    one.setSpeed(Vector(0, -speed));
    two.setSpeed(Vector(0,  speed));
    return {one, two};
}

// ---------------------------------------------------------------------------
// scenario B: N-body disk with roughly circular velocities (stress / timing)
// ---------------------------------------------------------------------------
std::vector<CircleParticle> make_disk(std::size_t n, double R) {
    std::vector<CircleParticle> p;
    p.reserve(n);

    std::mt19937 rng(12345);                 // deterministic
    std::uniform_real_distribution<double> rdist(0.3 * R, R);
    std::uniform_real_distribution<double> adist(0.0, 2.0 * PI);
    std::uniform_real_distribution<double> jitter(-0.02, 0.02);

    const double M = static_cast<double>(n); // total mass ≈ n (each mass = 1)
    for (std::size_t i = 0; i < n; ++i) {
        const double r = rdist(rng);
        const double a = adist(rng);
        const double x = r * std::cos(a);
        const double y = r * std::sin(a);

        // enclosed mass ≈ M * (r/R)²  →  v ≈ sqrt(G M r / R²)
        const double v = (r > 0.0) ? std::sqrt(G * M * r) / R : 0.0;

        const double vx = -v * std::sin(a) + jitter(rng);
        const double vy =  v * std::cos(a) + jitter(rng);

        p.push_back(CircleParticle(Vector(x, y), Vector(vx, vy), 0.02,
                                   sf::Color::White));
    }
    return p;
}

// ---------------------------------------------------------------------------
// integrator dispatch
// ---------------------------------------------------------------------------
enum class Integrator { Euler, Leapfrog, R3};

const char* name(Integrator i) {
    switch (i) {
        case Integrator::Euler:
            return "symplectic_euler";
        case Integrator::Leapfrog:
            return "leapfrog";
        case Integrator::R3:
            return "r3";
    }
}

void step(PhysicsEngine& engine, Integrator integ, double dt) {
    switch (integ) {
        case Integrator::Euler:    engine.calculateParticlesDefault(dt);   break;
        case Integrator::Leapfrog: engine.calculateParticlesLeapfrog(dt);  break;
        case Integrator::R3:       engine.calculateParticlesRK3(dt); break;
    }
}

// ---------------------------------------------------------------------------
// measurements
// ---------------------------------------------------------------------------
struct EnergyMetrics {
    double E0        = 0.0;
    double maxRel    = 0.0;
    double finalRel  = 0.0;
    double avgStepMs = 0.0;
    double totalMs   = 0.0;
};

// run `steps` steps, record energy error and per-step wall time.
// (energy is evaluated outside the timed region)
EnergyMetrics run_energy_benchmark(std::vector<CircleParticle> initial,
                                   Integrator integ, int steps, double dt) {
    auto v = std::make_unique<std::vector<CircleParticle>>(std::move(initial));
    PhysicsEngine engine(std::move(v));

    const double E0 = total_energy(engine.getParticles());

    // warm-up so the first timed step isn't polluted by cold caches
    for (int i = 0; i < 5; ++i) step(engine, integ, dt);

    EnergyMetrics out;
    out.E0 = E0;

    for (int s = 0; s < steps; ++s) {
        const auto t0 = std::chrono::steady_clock::now();
        step(engine, integ, dt);
        const auto t1 = std::chrono::steady_clock::now();
        out.totalMs += std::chrono::duration<double, std::milli>(t1 - t0).count();

        const double E   = total_energy(engine.getParticles());
        const double rel = std::abs(E - E0) / std::max(std::abs(E0), 1e-30);
        out.maxRel = std::max(out.maxRel, rel);
    }

    const double Ef = total_energy(engine.getParticles());
    out.finalRel  = std::abs(Ef - E0) / std::max(std::abs(E0), 1e-30);
    out.avgStepMs = out.totalMs / static_cast<double>(steps);
    return out;
}

// position error vs. exact circular orbit (two-body scenario only)
double run_two_body_position_error(const std::vector<CircleParticle>& initial,
                                   Integrator integ, int steps, double dt) {
    auto v = std::make_unique<std::vector<CircleParticle>>(initial);
    PhysicsEngine engine(std::move(v));

    for (int s = 0; s < steps; ++s) step(engine, integ, dt);

    const double angle = circular_omega(initial[0], initial[1]) * (steps * dt);
    const double cos_angle = std::cos(angle);
    const double sin_angle = std::sin(angle);
    const auto& p = engine.getParticles();

    // Rotate each initial position around the origin, the center of mass.
    auto error = [&](std::size_t i) {
        const auto& start = initial[i].getPos();
        const auto& end = p[i].getPos();
        const double x = start.getX() * cos_angle - start.getY() * sin_angle;
        const double y = start.getX() * sin_angle + start.getY() * cos_angle;
        return std::hypot(end.getX() - x, end.getY() - y);
    };
    const double error_a = error(0);
    const double error_b = error(1);
    return std::isfinite(error_b) ? std::max(error_a, error_b) : error_b;
}

} // namespace

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------
int main(int argc, char** argv) {
    Integrator integ{};
    bool have = false;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--euler")    == 0) { integ = Integrator::Euler;    have = true; }
        if (std::strcmp(argv[i], "--leapfrog") == 0) { integ = Integrator::Leapfrog; have = true; }
        if (std::strcmp(argv[i], "--r3") == 0) { integ = Integrator::R3; have = true; }
    }
    if (!have) {
        std::cerr << "usage: " << argv[0] << " [--euler | --leapfrog]\n";
        return 2;
    }

    // ---- two-body: exact-solution error + energy + step time ----
    constexpr int    TB_STEPS = 250;
    constexpr double TB_DT    = 0.04;      // t_final = 10

    const auto tb_init = make_two_body();
    const double tb_pos_err = run_two_body_position_error(tb_init, integ, TB_STEPS, TB_DT);
    const double tb_pos_err_half_dt =
        run_two_body_position_error(tb_init, integ, 2 * TB_STEPS, TB_DT / 2.0);
    const bool have_order = std::isfinite(tb_pos_err) && tb_pos_err > 0.0 &&
                            std::isfinite(tb_pos_err_half_dt) && tb_pos_err_half_dt > 0.0;
    const auto   tb_metrics = run_energy_benchmark(tb_init, integ, TB_STEPS, TB_DT);

    // ---- disk: many-body timing + energy ----
    constexpr int    DK_N     = 500;
    constexpr int    DK_STEPS = 200;
    constexpr double DK_DT    = 0.005;

    const auto dk_init    = make_disk(DK_N, 10.0);
    const auto dk_metrics = run_energy_benchmark(dk_init, integ, DK_STEPS, DK_DT);

    // ---- report ----
    auto print = [](const char* k, double v) {
        std::cout << "  " << k << " = " << v << "\n";
    };

    std::cout << "[" << name(integ) << "]\n";

    std::cout << "two_body:\n";
    print("n",                    2);
    print("steps",                TB_STEPS);
    print("dt",                   TB_DT);
    print("max_pos_error",        tb_pos_err);
    print("max_pos_error_half_dt", tb_pos_err_half_dt);
    if (have_order)
        print("p_obs", std::log2(tb_pos_err / tb_pos_err_half_dt));
    else
        std::cout << "  p_obs = undefined\n";
    print("initial_energy",       tb_metrics.E0);
    print("max_rel_energy_error", tb_metrics.maxRel);
    print("final_rel_energy_error", tb_metrics.finalRel);
    print("avg_step_ms",          tb_metrics.avgStepMs);

    std::cout << "disk:\n";
    print("n",                    DK_N);
    print("steps",                DK_STEPS);
    print("dt",                   DK_DT);
    print("initial_energy",       dk_metrics.E0);
    print("max_rel_energy_error", dk_metrics.maxRel);
    print("final_rel_energy_error", dk_metrics.finalRel);
    print("avg_step_ms",          dk_metrics.avgStepMs);

    // sanity: nothing exploded / no NaNs.  (Thresholds are loose — this is a
    // benchmark, not a correctness assertion.  Tighten if you want.)
    const bool ok =
        std::isfinite(tb_pos_err)               &&
        std::isfinite(tb_pos_err_half_dt)       &&
        std::isfinite(tb_metrics.maxRel)        &&
        std::isfinite(dk_metrics.maxRel)        &&
        std::isfinite(tb_metrics.avgStepMs)     &&
        std::isfinite(dk_metrics.avgStepMs)     &&
        tb_metrics.maxRel < 10.0                &&
        dk_metrics.maxRel < 10.0;

    return ok ? 0 : 1;
}
