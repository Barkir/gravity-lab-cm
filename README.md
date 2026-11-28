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

In the convergence regime, expect approximately first-order accuracy for Symplectic Euler and second-order accuracy for Leapfrog.

## Experiment #1

> Implement Direct calculation and Leapfrog calculation. Compare their errors.

## Final Comparison of Methods

| Method | Speed |
|---|---|
| Naive (Direct) | normal |
| Barnes–Hut | fast |
| FMM | very fast |

## Measurements

| Metric | Default ($N = 10^2$) | Default ($N = 10^3$) | Barnes–Hut ($N = 10^4$) |
|---|---|---|---|
| Acceleration compute avg time, ms | 2.3 | 204 | |
| Acceleration update avg time, ms  | 0.02 | 0.25 | |
| Drawing time, ms                  | 0.08 | 0.82 | |
| Full frame time, ms               | 2.4 | 205.07 | |