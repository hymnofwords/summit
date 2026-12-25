## The 60-second version

Instead of projecting triangles onto pixels (rasterisation, [[GFX-02]]), **ray tracing** reverses light's path: shoot a ray $\mathbf{r}(t) = \mathbf{o} + t\mathbf{d}$ from the camera through each pixel and find its **closest intersection** with the scene—analytically for spheres, via **Möller–Trumbore** for triangles, and via the **slab method** for axis-aligned bounding boxes ([[GFX-05.01]]).

Testing every ray against 10 million triangles is impossible without an acceleration structure. A **Bounding Volume Hierarchy (BVH)** wraps nearby primitives in nested AABBs—built cleanly with the **Surface Area Heuristic (SAH)**—cutting per-ray cost from $O(N)$ to **$O(\log N)$** ([[GFX-05.02]]).

Physically accurate rendering solves Kajiya's **rendering equation**, integrating incoming radiance weighted by the **BRDF** and cosine factor $\max(0, \hat{n}\cdot\omega_i)$ across the hemisphere ([[GFX-05.03]]). Because that recursive integral has no closed form, **Monte Carlo path tracing** averages random light paths—dramatically reducing noise with **importance sampling**, **next-event estimation**, **Russian roulette**, and **MIS** ([[GFX-05.04]]).

## Use this when

**Generating photorealistic imagery** with exact soft shadows, mirror/glossy reflections, refraction/caustics, and multi-bounce global illumination (colour bleeding!) ([[GFX-05.03]], [[GFX-05.04]]).

**Building a ray tracer from scratch** (CPU or GPU hardware RT cores) ([[GFX-05.01]], [[GFX-05.02]]).

**Baking lightmaps or ambient occlusion** for real-time games ([[GFX-05.04]]).

**Not this topic:** raw high-FPS primary triangle visibility without RT hardware is still dominated by rasterisation ([[GFX-02]], [[GFX-04]])—modern AAA engines **hybridise** both!

### Which object paints the pixel?

A camera ray meets a glass-free opaque red cup two metres away and a blue wall five metres away. Both intersections are real. Which one matters for the visible surface?

Choose the nearest intersection in front of the camera, the cup. From that point send a second ray towards a lamp. An object between the cup and lamp can block direct light even if the camera never sees it. The two rays answer separate questions about visibility and illumination.

## When you're stuck on a problem like this

1. **Offset secondary ray origins by `ε * n` (or `t_min = 1e-4`)!** Self-intersection with the triangle you just left creates speckly **"shadow acne"** across every surface ([[GFX-05.01]]).
2. **Always test the closer BVH child box first**, and skip the farther child completely whenever its `t_near >= best_t`! ([[GFX-05.02]]).
3. **Remember to divide by the sampling PDF $p(\omega_i)$ in Monte Carlo!** Forgetting $1/p(\omega_i)$ either darkens or blows up energy conservation ([[GFX-05.04]]).
4. **Prevent infinite bounces unbiasedly with Russian roulette**—and divide surviving throughput by survival probability `q`! ([[GFX-05.04]]).

### Three classic pitfalls

**Using a uniform `1/(2π)` hemisphere PDF for a glossy mirror.** Almost every random ray misses the tiny light/highlight peak, causing brutal flickering fireflies—**importance-sample the BRDF or lights**!

**Forgetting to negate/normalise inside Snell's law refraction.** Always check whether the ray is *entering* (`dot(d, n) < 0`) or *exiting* glass, flip `n` accordingly, and handle **total internal reflection**!

**Expecting unbiased path tracing to converge instantly.** Monte Carlo standard error shrinks only as **$O(1/\sqrt{N})$**: cutting noise in half takes **$4\times$ as many samples** (which is why modern renderers pair low-SPP path tracing with **AI/spatial-temporal denoisers**!).

## Cheat card

| concept | formula |
|---|---|
| Ray | $\mathbf{r}(t) = \mathbf{o} + t\mathbf{d}$, $\;t \in [t_{\min}, t_{\max}]$ |
| Ray–sphere quadratic | $a = \mathbf{d}\cdot\mathbf{d}$, $\;h = (\mathbf{o}-\mathbf{c})\cdot\mathbf{d}$, $\;c = \|\mathbf{o}-\mathbf{c}\|^2 - R^2$ |
| Möller–Trumbore | solves $\mathbf{o} + t\mathbf{d} = \mathbf{v}_0 + u\mathbf{e}_1 + v\mathbf{e}_2$ directly ($u,v \ge 0, u+v \le 1$) |
| BVH SAH split cost | $C = C_{\text{trav}} + \frac{SA(L)}{SA(P)} N_L C_{\text{isect}} + \frac{SA(R)}{SA(P)} N_R C_{\text{isect}}$ |
| Rendering equation | $L_o = L_e + \int_{\Omega} f_r(\omega_i, \omega_o)\, L_i(\omega_i)\, (\hat{n}\cdot\omega_i)\, d\omega_i$ |
| Monte Carlo estimator | $\hat{I} = \frac{1}{N} \sum_{i=1}^{N} \frac{f(X_i)}{p(X_i)}$ (error shrinks as $O(1/\sqrt{N})$!) |
| Cosine-weighted diffuse | $p(\omega_i) = \frac{\cos\theta}{\pi} \implies \frac{(\rho/\pi)\cos\theta}{\cos\theta/\pi} = \rho$! |

**Check you have it.** You should be able to derive the ray–sphere intersection, explain how Möller–Trumbore avoids computing a plane equation first, compute the SAH split cost for a BVH node, write Kajiya's rendering equation, and explain why cosine-weighted sampling cancels cleanly to `albedo`.
