document.addEventListener('DOMContentLoaded', () => {

    // ── Theme Toggle ──────────────────────────────────────────────
    const themeToggle = document.getElementById('theme-toggle');
    const html = document.documentElement;

    // Default: dark
    const saved = localStorage.getItem('theme') || 'dark';
    html.setAttribute('data-theme', saved);
    updateThemeIcon(saved);

    if (themeToggle) {
        themeToggle.addEventListener('click', () => {
            const next = html.getAttribute('data-theme') === 'dark' ? 'light' : 'dark';
            html.setAttribute('data-theme', next);
            localStorage.setItem('theme', next);
            updateThemeIcon(next);
            // Re-render chart if on goals page
            if (typeof renderChart === 'function') {
                if (window.goalChartInstance) window.goalChartInstance.destroy();
                renderChart();
            }
        });
    }

    function updateThemeIcon(theme) {
        const icon = themeToggle && themeToggle.querySelector('i');
        if (!icon) return;
        icon.className = theme === 'dark' ? 'fas fa-sun' : 'fas fa-moon';
    }

    // ── Mobile Menu ──────────────────────────────────────────────
    const menuToggle = document.querySelector('.menu-toggle');
    const navLinks   = document.querySelector('.nav-links');
    if (menuToggle && navLinks) {
        menuToggle.addEventListener('click', () => navLinks.classList.toggle('active'));
        navLinks.querySelectorAll('a').forEach(a => a.addEventListener('click', () => navLinks.classList.remove('active')));
    }

    // ── Notification ──────────────────────────────────────────────
    const notif      = document.getElementById('notification');
    const notifMsg   = document.getElementById('notification-message');
    const closeNotif = document.getElementById('close-notification');
    let notifTimer;

    window.showNotification = function(msg) {
        if (!notif || !notifMsg) return;
        notifMsg.textContent = msg;
        notif.classList.remove('hidden');
        clearTimeout(notifTimer);
        notifTimer = setTimeout(() => notif.classList.add('hidden'), 4000);
    };

    if (closeNotif) closeNotif.addEventListener('click', () => { notif.classList.add('hidden'); clearTimeout(notifTimer); });

    // Welcome notification (only on home page)
    if (notif && document.querySelector('.hero')) {
        setTimeout(() => showNotification('Welcome back! Time to crush your goals 💪'), 3000);
    }

    // ── Scroll Animation ──────────────────────────────────────────
    const animEls = document.querySelectorAll('.animate-in');
    if (animEls.length) {
        const obs = new IntersectionObserver(entries => {
            entries.forEach(e => { if (e.isIntersecting) { e.target.style.animationPlayState = 'running'; } });
        }, { threshold: 0.12 });
        animEls.forEach(el => { el.style.animationPlayState = 'paused'; obs.observe(el); });
    }
});
