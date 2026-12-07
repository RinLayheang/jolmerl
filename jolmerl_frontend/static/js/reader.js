// Reader: arrow keys turn the page, and the reader can change the text size.
(() => {
  document.addEventListener('keydown', (event) => {
    if (event.altKey || event.ctrlKey || event.metaKey) return;
    const tag = (event.target.tagName || '').toLowerCase();
    if (tag === 'input' || tag === 'textarea' || tag === 'select') return;
    const link = document.getElementById(event.key === 'ArrowLeft' ? 'prev-page' : event.key === 'ArrowRight' ? 'next-page' : '');
    if (link) link.click();
  });

  const sheet = document.getElementById('sheet');
  if (!sheet) return;
  const root = document.documentElement;
  const sizes = [15, 16, 17, 18, 20, 22, 24, 28];
  let index = sizes.indexOf(Number(localStorage.getItem('jm-text-size')));
  if (index < 0) index = 3;
  function apply() {
    root.style.setProperty('--reader-size', sizes[index] + 'px');
    localStorage.setItem('jm-text-size', String(sizes[index]));
  }
  document.getElementById('font-down').addEventListener('click', () => { index = Math.max(0, index - 1); apply(); });
  document.getElementById('font-up').addEventListener('click', () => { index = Math.min(sizes.length - 1, index + 1); apply(); });
  apply();
  sheet.focus({ preventScroll: true });
})();
