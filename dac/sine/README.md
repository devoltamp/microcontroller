### steps;
- 0 to 5v -- `0x00` to `0xFF`, each digital step;

$$\frac{5.0\text{ V}}{255} \approx 19.61\text{ mV per step}$$
- to get a **shifted sine wave** swinging from **0 V** to **1.0 V peak** (centered at a **0.5 V DC offset**):  

$$\text{Peak digital value} = \frac{1.0\text{ V}}{5.0\text{ V}} \times 255 = 51$$

$$\text{Midpoint (offset)} = \frac{51}{2} = \boxed{25.5} \approx 25\text{ or }26$$  

---
### main;
$$V_{\text{dac}} (i/p) = \Big( 1 \cdot \sin(2\pi f t) + 1 \Big) \times 25.6$$

$$25.5 + 25.5 \sin\left(\frac{2\pi n}{20}\right)$$
> $n = 0 \dots 19$, in radians, produces one full sine cycle over 20 samples
