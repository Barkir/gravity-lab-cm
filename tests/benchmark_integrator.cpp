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
//   r_A(t) = (-cos(ωt),  sin(ωt)),  r_B(t) = ( cos(ωt), -sin(ωt))
//   ω = v / r,  v = sqrt(G m / 4)  (exact for this configuration)
// ---------------------------------------------------------------------------
std::vector<CircleParticle> make_two_body() {
    std::vector<CircleParticle> p;
    CircleParticle one(Vector(400, 300), Vector(0, 0), 5);
    CircleParticle two(Vector(500, 300), Vector(0, 0), 5);

    const double G = 1.0; 
    const double distance = 100;

    const double m1 = one.getMass();
    const double m2 = two.getMass();
    const double totalMass = m1 + m2;

    const double omega = std::sqrt(
        G * totalMass / (distance * distance * distance)
    );

    one.setSpeed(Vector(
        0,
        -omega * distance * m2 / totalMass
    ));

    two.setSpeed(Vector(
        0,
        omega * distance * m1 / totalMass
    ));
    p.push_back(one);
    p.push_back(two);
    return p;
}

double omega_for_mass(double m) { return 0.5 * std::sqrt(G * m); }  // v/r with r = 1

Vector exact_pos_a(double t, double m) {
    const double w = omega_for_mass(m);
    return Vector(-std::cos(w * t),  std::sin(w * t));
}
Vector exact_pos_b(double t, double m) {
    const double w = omega_for_mass(m);
    return Vector( std::cos(w * t), -std::sin(w * t));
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
enum class Integrator { Euler, Leapfrog };

const char* name(Integrator i) {
    return i == Integrator::Euler ? "symplectic_euler" : "leapfrog";
}

void step(PhysicsEngine& engine, Integrator integ, double dt) {
    switch (integ) {
        case Integrator::Euler:    engine.calculateParticlesDefault(dt);   break;
        case Integrator::Leapfrog: engine.calculateParticlesLeapfrog(dt);  break;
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
    const double m = initial[0].getMass();

    auto v = std::make_unique<std::vector<CircleParticle>>(initial);
    PhysicsEngine engine(std::move(v));

    for (int s = 0; s < steps; ++s) step(engine, integ, dt);

    const double t = steps * dt;
    const auto& p  = engine.getParticles();

    const Vector dA = p[0].getPos() - exact_pos_a(t, m);
    const Vector dB = p[1].getPos() - exact_pos_b(t, m);
    return std::max(dA.getLength(), dB.getLength());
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
    }
    if (!have) {
        std::cerr << "usage: " << argv[0] << " [--euler | --leapfrog]\n";
        return 2;
    }

    // ---- two-body: exact-solution error + energy + step time ----
    constexpr int    TB_STEPS = 10000;
    constexpr double TB_DT    = 0.01;      // t_final = 100 ≈ 8 orbital periods

    const auto tb_init = make_two_body();
    const double tb_pos_err = run_two_body_position_error(tb_init, integ, TB_STEPS, TB_DT);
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
        std::isfinite(tb_metrics.maxRel)        &&
        std::isfinite(dk_metrics.maxRel)        &&
        std::isfinite(tb_metrics.avgStepMs)     &&
        std::isfinite(dk_metrics.avgStepMs)     &&
        tb_metrics.maxRel < 10.0                &&
        dk_metrics.maxRel < 10.0;

    return ok ? 0 : 1;
}