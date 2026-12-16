# Computational Mathematics Project

## Modeling a Gravity System in C++

> **GOAL:** Build a program that can handle large numbers of particles in a
> gravity field. Try out various methods for computing gravity.

## Theoretical Background

### Direct Calculation

Calculate acceleration by summing all pairwise interactions:

$$
\mathbf{a}_i = G \sum_{j \ne i} m_j \frac{\mathbf{r}_j - \mathbf{r}_i}{\|\mathbf{r}_j - \mathbf{r}_i\|^3}.
$$

Self-interaction is excluded. Computational complexity is $O(N^2)$.

### Barnes–Hut

Approximate a distant particle group by its total mass located at its center of mass:

$$
M = \sum_j m_j, \qquad \mathbf{c} = \frac{\sum_j m_j \mathbf{r}_j}{M}.
$$

Accept the approximation when:

$$
\frac{s}{\|\mathbf{c} - \mathbf{r}_i\|} < \theta,
$$

where $s$ is the cell size and $\theta$ controls the opening criterion.

The cell contributes:

$$
\mathbf{a}_i^{\text{cell}} \approx G M \frac{\mathbf{c} - \mathbf{r}_i}{\|\mathbf{c} - \mathbf{r}_i\|^3}.
$$

Otherwise, traverse its children. A cell containing the target particle must always be opened.

### Fast Multipole Method

Represent the spatial distribution of a group using multipole moments about its center $c_s$:

$$
M_\alpha = \sum_j m_j (\mathbf{r}_j - \mathbf{c}_s)^\alpha.
$$

Approximate its gravitational potential using a truncated expansion:

$$
\phi(\mathbf{x}) \approx -G \sum_{|\alpha| \le P} \frac{(-1)^{|\alpha|}}{\alpha!} M_\alpha \, \partial^\alpha K(\mathbf{x} - \mathbf{c}_s),
\qquad K(\mathbf{r}) = \frac{1}{\|\mathbf{r}\|}.
$$

Here $\alpha$ is a multi-index and $P$ is the expansion order.

Convert distant source expansions into local expansions shared by a group of target particles:

$$
\phi(\mathbf{x}) \approx \sum_{|\beta| \le P} L_\beta (\mathbf{x} - \mathbf{c}_t)^\beta.
$$

Translate expansions through the spatial hierarchy. Calculate nearby interactions directly.

Obtain acceleration by differentiating the potential:

$$
\mathbf{a} = -\nabla \phi.
$$

### Symplectic Euler

A first-order time integrator:

$$
\begin{aligned}
\mathbf{v}^{n+1} &= \mathbf{v}^n + \Delta t \, \mathbf{a}(\mathbf{r}^n), \\
\mathbf{r}^{n+1} &= \mathbf{r}^n + \Delta t \, \mathbf{v}^{n+1}.
\end{aligned}
$$

### Leapfrog

A symmetric second-order integrator using kick–drift–kick steps:

$$
\begin{aligned}
\mathbf{v}^{n+1/2} &= \mathbf{v}^n + \frac{\Delta t}{2} \mathbf{a}(\mathbf{r}^n), \\
\mathbf{r}^{n+1} &= \mathbf{r}^n + \Delta t \, \mathbf{v}^{n+1/2}, \\
\mathbf{v}^{n+1} &= \mathbf{v}^{n+1/2} + \frac{\Delta t}{2} \mathbf{a}(\mathbf{r}^{n+1}).
\end{aligned}
$$

### Numerical Error

Compare approximate accelerations against Direct:

$$
e_a = \frac{\|\mathbf{a}^{\text{approx}} - \mathbf{a}^{\text{Direct}}\|_2}{\|\mathbf{a}^{\text{Direct}}\|_2}.
$$

Estimate integration order against an analytical solution:

$$
p_{\text{obs}} = \log_2 \frac{e(\Delta t)}{e(\Delta t / 2)}.
$$

Here $e(\Delta t)$ is the larger of the two particles' position errors against the exact orbit at the final time. For each integrator, start both runs from the same initial conditions and double the step count when halving $\Delta t$ so both runs end at the same time.

In the convergence regime, halving the timestep reduces the error by about a factor of 2 for Symplectic Euler ($p \approx 1$) and by about a factor of 4 for Leapfrog ($p \approx 2$). To compare the two integrators directly, take the ratio of their errors at the same timestep.


## Usage

```
chmod +x build.sh
build.sh
```
also you'll need sfml lib to see the vizualisation. load it with your packet manager. im lazy to find the command sry

then you can run 

`./spawner 100 --leapfrog` - 100 particles viz with leapfrog method used to calculate gravity

`./twobodies` - viz of two bodies circular orbit.  

`ctest --output-on-failure --test-dir=build` - some tests to check accuracy and alignment on your pc with the result below

## Measurements

| Metric | Default ($N = 10^2$) | Default ($N = 10^3$) | Barnes–Hut ($N = 10^4$) |
|---|---|---|---|
| Acceleration compute avg time, ms | 2.3 | 204 | |
| Acceleration update avg time, ms  | 0.02 | 0.25 | |
| Drawing time, ms                  | 0.08 | 0.82 | |
| Full frame time, ms               | 2.4 | 205.07 | |

### Two-body circular orbit

Both runs end at $T=10$. The coarse run takes 250 steps at $\Delta t=0.04$, and the fine run takes 500 steps at $\Delta t=0.02$.

| Quantity | Symplectic Euler | Leapfrog |
|---|---|---|
| Position error at $T=10$, $\Delta t=0.04$ | 0.0158163 | 0.000865923 |
| Position error at $T=10$, $\Delta t=0.02$ | 0.00826008 | 0.000207258 |
| Observed order $p_{\text{obs}}$ | 0.937182 | 2.06281 |
| Initial energy E₀ | -0.25 | -0.25 |
| Max relative energy error, $\Delta t=0.04$ | 4.00027 × 10⁻⁴ | 1.42386 × 10⁻⁶ |
| Final relative energy error, $\Delta t=0.04$ | 1.20785 × 10⁻⁴ | 9.49577 × 10⁻⁷ |
| Average wall time per step, $\Delta t=0.04$ | 0.00349732 ms | 0.00363351 ms |

At $\Delta t=0.04$, Leapfrog's final position error was about $1/18$ of Symplectic Euler's ($0.0158163 / 0.000865923 \approx 18.3$).

Run `ctest --test-dir build -L benchmark -V` to see the benchmark output.

### Disk (N = 500, 200 steps, Δt = 0.005)

| Quantity | Symplectic Euler | Leapfrog |
|---|---|---|
| Initial energy E₀ | -13840.3 | -13840.3 |
| Max relative energy error | 0.571234 | 0.84049 |
| Final relative energy error | 0.506191 | 0.506483 |
| Average wall time per step | 100.148 ms | 165.877 ms |


### final results (im lazy ha)

```
[r3]
two_body:
  n = 2
  steps = 250
  dt = 0.04
  max_pos_error = 2.1331e-05
  max_pos_error_half_dt = 9.38618e-06
  p_obs = 1.18434
  initial_energy = -0.25
  max_rel_energy_error = 7.15267e-06
  final_rel_energy_error = 7.15267e-06
  avg_step_ms = 0.0138674
disk:
  n = 500
  steps = 200
  dt = 0.005
  initial_energy = -13840.3
  max_rel_energy_error = 1.11538
  final_rel_energy_error = 0.506734
  avg_step_ms = 236.289


[leapfrog]
two_body:
  n = 2
  steps = 250
  dt = 0.04
  max_pos_error = 0.000865923
  max_pos_error_half_dt = 0.000207258
  p_obs = 2.06281
  initial_energy = -0.25
  max_rel_energy_error = 1.42386e-06
  final_rel_energy_error = 9.49577e-07
  avg_step_ms = 0.00735414
disk:
  n = 500
  steps = 200
  dt = 0.005
  initial_energy = -13840.3
  max_rel_energy_error = 0.84049
  final_rel_energy_error = 0.506483
  avg_step_ms = 156.931

[symplectic_euler]
two_body:
  n = 2
  steps = 250
  dt = 0.04
  max_pos_error = 0.0158163
  max_pos_error_half_dt = 0.00826008
  p_obs = 0.937182
  initial_energy = -0.25
  max_rel_energy_error = 0.000400027
  final_rel_energy_error = 0.000120785
  avg_step_ms = 0.0038456
disk:
  n = 500
  steps = 200
  dt = 0.005
  initial_energy = -13840.3
  max_rel_energy_error = 0.571234
  final_rel_energy_error = 0.506191
  avg_step_ms = 90.5973
```