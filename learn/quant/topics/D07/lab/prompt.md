# Lab · Risk penalty under test

1. Code f(w) = mu·w - (k/2) wᵀΣw, its gradient and its Hessian.
2. Compare the gradient with central differences along 20 random unit directions.
3. Include a point where one component of the gradient is near zero; compare absolute errors there, not relative ones.
4. Find the best w and check the Hessian eigenvalues.
5. Run your flat-point test on f = xy and show that testing only the axes misses the saddle.
