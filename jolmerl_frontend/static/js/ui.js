document.addEventListener('submit', (event) => {
  const message = event.target.dataset.confirm;
  if (message && !window.confirm(message)) event.preventDefault();
});

const menuToggle = document.querySelector('.menu-toggle');

if (menuToggle && CSS.supports('selector(:has(*))')) {
  menuToggle.hidden = false;
  menuToggle.addEventListener('click', () => {
    const isOpen = menuToggle.getAttribute('aria-expanded') === 'true';
    menuToggle.setAttribute('aria-expanded', String(!isOpen));
  });
  menuToggle.closest('.sidebar').addEventListener('keydown', (event) => {
    if (event.key !== 'Escape' || menuToggle.getAttribute('aria-expanded') !== 'true' || !menuToggle.getClientRects().length) return;

    menuToggle.setAttribute('aria-expanded', 'false');
    menuToggle.focus();
  });
}

// Progress bars: the page gives the percent in aria-valuenow; draw the bar from it.
document.querySelectorAll('.progress[aria-valuenow]').forEach((bar) => {
  const percent = Math.min(100, Math.max(0, Number(bar.getAttribute('aria-valuenow')) || 0));
  const fill = bar.querySelector('span');
  if (fill) fill.style.width = percent + '%';
});
