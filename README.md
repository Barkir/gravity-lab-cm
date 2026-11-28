# computational mathematics project 

## modeling gravity system in c++

> GOAL: make a program to count large numbers of particles in a gravity field. Try out various methods for calculating gravity
## Theoretical background

### Direct calculation

Calculate acceleration by summing all pairwise interactions:

$$
\mathbf a_i =
G\sum_{j\ne i}
m_j\frac{\mathbf r_j-\mathbf r_i}
{\|\mathbf r_j-\mathbf r_i\|^3}.
$$

Self-interaction is excluded. Computational complexity is O(N²).

### Barnes–Hut

Approximate a distant particle group by its total mass
located at its center of mass:

$$
M=\sum_jm_j,
\qquad
\mathbf c=\frac{\sum_jm_j\mathbf r_j}{M}.
$$

Accept the approximation when:

$$
\frac{s}{\|\mathbf c-\mathbf r_i\|}<\theta,
$$

where s is the cell size and theta controls the opening criterion.

The cell contributes:

$$
\mathbf a_i^{cell}\approx
GM\frac{\mathbf c-\mathbf r_i}
{\|\mathbf c-\mathbf r_i\|^3}.
$$

Otherwise, traverse its children. A cell containing the target
particle must always be opened.

### Fast Multipole Method

Represent the spatial distribution of a group using
multipole moments about its center c_s:

$$
M_\alpha=\sum_jm_j(\mathbf r_j-\mathbf c_s)^\alpha.
$$

Approximate its gravitational potential using a truncated expansion:

$$
\phi(\mathbf x)\approx
-G\sum_{|\alpha|\le P}
\frac{(-1)^{|\alpha|}}{\alpha!}
M_\alpha\,
\partial^\alpha K(\mathbf x-\mathbf c_s),
\qquad
K(\mathbf r)=\frac1{\|\mathbf r\|}.
$$

Here alpha is a multi-index and P is the expansion order.

Convert distant source expansions into local expansions
shared by a group of target particles:

$$
\phi(\mathbf x)\approx
\sum_{|\beta|\le P}
L_\beta(\mathbf x-\mathbf c_t)^\beta.
$$

Translate expansions through the spatial hierarchy.
Calculate nearby interactions directly.

Obtain acceleration by differentiating the potential:

$$

\mathbf a=-\nabla\phi.

$$

### Symplectic Euler

A first-order time integrator:

$$

\mathbf v^{n+1}
=
\mathbf v^n+\Delta t\,\mathbf a(\mathbf r^n),

$$

$$

\mathbf r^{n+1}
=
\mathbf r^n+\Delta t\,\mathbf v^{n+1}.

$$

### Leapfrog

A symmetric second-order integrator using kick–drift–kick steps:

$$

\begin{aligned}
\mathbf v^{n+1/2}
&=\mathbf v^n+\frac{\Delta t}{2}\mathbf a(\mathbf r^n),\\
\mathbf r^{n+1}
&=\mathbf r^n+\Delta t\,\mathbf v^{n+1/2},\\
\mathbf v^{n+1}
&=\mathbf v^{n+1/2}
+\frac{\Delta t}{2}\mathbf a(\mathbf r^{n+1}).
\end{aligned}

$$

### Numerical error

Compare approximate accelerations against Direct:

$$
e_a=
\frac{\|\mathbf a^{approx}-\mathbf a^{Direct}\|_2}
{\|\mathbf a^{Direct}\|_2}.
$$

Estimate integration order against an analytical solution:

$$
p_{\mathrm{obs}}
=
\log_2\frac{e(\Delta t)}{e(\Delta t/2)}.
$$

In the convergence regime, expect approximately first-order
accuracy for symplectic Euler and second-order accuracy for Leapfrog.
### Experiment #1
> Implement direct calculation and Leapfrog calculation. Compare their errors.



### Final comparison of methods
| Methods | speed | 
|---------|--------|
| Naive | normal | 
| Barnes-Hut | fast| 
| FMM | very fast ha |



#### Measurements
| | Default | Default | Barnes-Hut |
|--|--------|------------|-----|
| number of particles               | 10^2  | 10^3      | 10^4  | 
| acceleration compute avg time, ms | 2.3   | 204       |       | 
| acceleration update avg time, ms  | 0.02  | 0.25      |       | 
| drawing time, ms                  | 0.08  | 0.82      |       | 
| full frame time, ms               | 2.4   | 205.07    |       | 