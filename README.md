# computational mathematics project 

## modeling gravity system in c++

> GOAL: make a program to count large numbers of particles in a gravity field. Try out various methods for calculating gravity

### Experiment #1
> Implement direct calculation and Leapfrog calculation. Compare their errors.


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