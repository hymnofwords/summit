// Runs before the first paint. A new window starts at the opening screen; a reload stays in the account.
if (sessionStorage.getItem('summit-entered')) document.documentElement.classList.add('fx-entered');
if (localStorage.getItem('summit-reduced-motion')) document.documentElement.classList.add('reduced-motion');
