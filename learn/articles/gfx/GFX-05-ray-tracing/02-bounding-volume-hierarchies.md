---
id: GFX-05.02
title: "Bounding volume hierarchies"
level: L5
hard: false
prereqs: ["GFX-05.01"]
cues: ["BVH", "bounding volume hierarchy", "SAH", "surface area heuristic", "acceleration structure", "kd-tree", "ordered traversal", "RTX hardware ray tracing", "binned SAH"]
---

> [!story] Skipping 99.99% of the forest with one box check
> A movie frame might have 50 million triangles and 100 million rays—**5 quadrillion naive triangle tests per frame**! Put a big invisible shoebox around each tree, another around each grove, and another around the entire forest. If a ray misses the forest box, skip all 50 million triangles in **one comparison**!

### What is a BVH?

A **Bounding Volume Hierarchy (BVH)** is a binary tree of nested **Axis-Aligned Bounding Boxes (AABBs)** partitioning the **scene's primitives** (unlike a *spatial* k-d tree, which splits space and duplicates straddling triangles!).
- **Root:** tight AABB enclosing the entire scene.
- **Internal node:** AABB tightly wrapping both child AABBs (children *may* overlap in space, yet every triangle lives in **exactly one leaf**—guaranteed $O(N)$ memory!).
- **Leaf:** 1–8 triangles (or primitives).

Traversing a BVH tests a ray against the root AABB; only if it hits do we descend—cutting average ray cost from $O(N)$ down to **$O(\log N)$**!

### Building a fast BVH: the Surface Area Heuristic (SAH)

Splitting at the median triangle count creates tall skinny boxes that waste huge empty air. The **Surface Area Heuristic (SAH)** asks the exact right probabilistic question:

> For a random ray hitting parent box $P$, the probability it also hits child box $C \subseteq P$ is proportional to its **surface area ratio $\frac{\text{SA}(C)}{\text{SA}(P)}$**!

Therefore, splitting parent $P$ into left child $L$ ($N_L$ primitives) and right child $R$ ($N_R$ primitives) has expected traversal + intersection cost:

$$C(L, R) = C_{\text{trav}} + \frac{\text{SA}(L)}{\text{SA}(P)}\, N_L\, C_{\text{isect}} + \frac{\text{SA}(R)}{\text{SA}(P)}\, N_R\, C_{\text{isect}}$$

If the best split costs *more* than just testing all $N$ triangles directly ($N \cdot C_{\text{isect}}$), stop and make a leaf!

*(To build in $O(N \log N)$ instead of $O(N^2)$, use **binned SAH**: project primitive centroids onto X, Y, Z axes into e.g. `12–16` buckets per axis, sweep prefix/suffix bounding boxes, and pick the lowest-cost bucket boundary!)*

### Fast iterative traversal tricks

```pseudo
function traverse_bvh(ray, root):
    stack = [root]
    hit = None
    while stack not empty:
        node = stack.pop()
        if node is leaf:
            for tri in node.tris:
                test_hit(ray, tri, hit)   // shrinks ray.t_max on closer hit!
        else:
            t_L = intersect_aabb(ray, node.left.box)
            t_R = intersect_aabb(ray, node.right.box)
            // Push FARTHER child first so NEARER child pops first!
            if t_L < t_R:
                if t_R < ray.t_max: stack.push(node.right)
                if t_L < ray.t_max: stack.push(node.left)
            else:
                if t_L < ray.t_max: stack.push(node.left)
                if t_R < ray.t_max: stack.push(node.right)
    return hit
```

- **Visit nearer child first!** Finding a close hit early shrinks **`ray.t_max`**, allowing the farther child box behind it to be skipped completely when popped!
- **Shadow (any-hit) rays:** Exit traversal on the **very first** hit found (never need the closest hit!)—often 2–3× faster!
- **Wide BVHs (BVH4 / BVH8):** Pack 4 or 8 child boxes into one node to test all children simultaneously using SIMD / GPU RT cores!
- **Instancing (TLAS / BLAS):** Keep **one** Bottom-Level Acceleration Structure (BLAS) per unique mesh (say 1 tree), and put 10,000 lightweight transformed pointers inside a Top-Level Acceleration Structure (TLAS)—huge forests use almost zero extra RAM!

> [!pause] Check your understanding
> In the SAH formula, why does a **smaller surface area** child box win over a balanced 50/50 split that wraps one huge triangle plus a tiny cluster with vast empty space?
>
> <details class="answer">
> <summary>Show answer</summary>
> Because a random ray hitting the parent box hits a child with probability proportional to its **surface area** $\text{SA}(C) / \text{SA}(P)$! Isolating the huge triangle into its own box keeps the dense cluster's box *tiny*, so almost no rays waste time descending into the cluster!
> </details>
