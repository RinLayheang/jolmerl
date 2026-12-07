// Register page: show the cute character for the username while the user types.
(() => {
  const input = document.getElementById('username');
  const picture = document.getElementById('avatar-preview');
  if (!input || !picture) return;
  let timer = null;
  function update() {
    const name = input.value.trim().toLowerCase().replace(/[^a-z0-9_]/g, '');
    picture.src = '/avatar/' + (name || 'welcome');
  }
  input.addEventListener('input', () => {
    clearTimeout(timer);
    timer = setTimeout(update, 150);
  });
  update();
})();
