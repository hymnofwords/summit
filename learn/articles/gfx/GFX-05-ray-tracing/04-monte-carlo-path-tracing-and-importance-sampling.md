---
id: GFX-05.04
title: "Monte Carlo path tracing and importance sampling"
level: L6
hard: true
prereqs: ["GFX-05.03", "PRB-01"]
cues: ["path tracing", "Monte Carlo integration", "importance sampling", "cosine-weighted hemisphere", "Russian roulette", "next-event estimation", "multiple importance sampling", "MIS", "fireflies", "denoising"]
---

> [!story] Solving an infinite-dimensional integral by rolling dice
> You cannot integrate Kajiya's rendering equation ([[GFX-05.03]]) analytically over a cluttered room with glass vases and sunlight. **Monte Carlo path tracing** solves it with breathtaking elegance: shoot dozens or thousands of **random zigzag rays** from each pixel, bounce them off surfaces until they hit a light (or die), and **average** their returned colours. No tricks, no approximations—given enough samples, it converges to **exact reality**!

### Monte Carlo integration in one line

To estimate any integral $I = \int_D f(x)\, dx$, draw $N$ independent random samples $X_i$ from *any* probability density $p(x)$ (strictly $> 0$ wherever $f(x) \neq 0$):

$$\hat{I}_N = \frac{1}{N} \sum_{i=1}^{N} \frac{f(X_i)}{p(X_i)}$$

- **Unbiased:** $\mathbb{E}[\hat{I}_N] = I$ **always**—even with just $N = 1$ sample!
- **Convergence rate:** Standard deviation (visual noise) shrinks as **$O\!\left(\frac{1}{\sqrt{N}}\right)$**—completely **independent of dimension**! *(Downside: cutting noise in half requires $4\times$ the samples!)*

### Applying it to one bounce: path tracing loop

```pseudo
function trace_path(ray, scene):
    radiance = (0, 0, 0)
    throughput = (1, 1, 1)
    for bounce = 0 to MAX_BOUNCES:
        hit = scene.intersect(ray)
        if not hit:
            radiance += throughput * scene.sky_env(ray.dir)
            break
        radiance += throughput * hit.material.emission
        // Sample next incoming direction wi with PDF p(wi)
        (wi, brdf, pdf) = hit.material.sample(ray.dir, hit.normal)
        cos_theta = max(dot(hit.normal, wi), 0.0)
        if pdf <= 0 or cos_theta <= 0: break
        throughput *= brdf * cos_theta / pdf
        // Russian roulette after bounce 3 (unbiased termination!)
        if bounce >= 3:
            q = min(max_component(throughput), 0.95)
            if rand() > q: break
            throughput /= q        // boosts survivors to stay unbiased!
        ray = Ray(hit.p + 1e-4 * hit.normal, wi)
    return radiance
```

### Four variance-reduction weapons (killing noise without losing bias!)

1. **Importance sampling:** Noise is minimised when your PDF **$p(\omega_i)$ mimics the shape of $f(\omega_i)$**!
   - **Cosine-weighted hemisphere sampling** (for Lambertian diffuse): sample $p(\omega_i) = \frac{\cos\theta}{\pi}$! Plug into the throughput weight:
     $$\frac{(\rho / \pi) \cdot \cos\theta}{\cos\theta / \pi} = \mathbf{\rho}$$
     Everything cancels cleanly to just **albedo $\rho$**—zero wasted grazing rays!
   - **GGX VNDF sampling** (for glossy metals/plastics): concentrate rays inside the narrow specular reflection lobe!

2. **Next-Event Estimation (NEE — direct light sampling):** Waiting for a tiny random bounce to accidentally bump into a small ceiling bulb wastes 99% of paths (black noisy images!). At *every* bounce, **explicitly shoot a shadow ray straight to a randomly picked light source** (integrating over light *area* with the geometry conversion term $\frac{\cos\theta_x \cos\theta_y}{d^2}$)!

3. **Multiple Importance Sampling (MIS — Veach & Guibas, 1995):**
   - For **tiny bulbs + rough walls**, **light sampling (NEE)** has low noise and BRDF sampling misses badly.
   - For **huge area lights + near-mirrors**, **BRDF sampling** nails the highlight and light sampling misses badly!
   - **MIS (Balance / Power Heuristic)** combines **both** estimators with weight $w_k = \frac{p_k^2}{\sum_j p_j^2}$, automatically giving near-100% weight to whichever strategy had lower variance—staying **strictly unbiased**!

4. **Russian Roulette:** Randomly terminate low-throughput paths with probability $1 - q$, dividing survivors' throughput by $q$. Expected value is unchanged ($q \cdot \frac{x}{q} + (1-q)\cdot 0 = x$), guaranteeing paths finish fast without arbitrary dark truncation bias!

*(Finally, modern real-time path tracers shoot only **1–4 samples per pixel** and clean up residual noise with **spatiotemporal denoisers** guided by normal/depth/motion-vector G-buffers!)*

> [!pause] Check your understanding
> In Russian roulette, if a path's throughput drops to `0.10` and you terminate it with probability `90%` (`q = 0.10` survival chance), what must you multiply the surviving path's throughput by to keep the image **unbiased**?
>
> <details class="answer">
> <summary>Show answer</summary>
> Divide by `q = 0.10` (i.e. multiply by **`10×`**!), raising throughput back to `1.0`! Check the expectation: `0.10 * 1.0 + 0.90 * 0 = 0.10`—identical expected brightness, with 90% fewer wasted rays!
> </details>
