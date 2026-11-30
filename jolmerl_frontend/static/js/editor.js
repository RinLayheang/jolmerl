// Writing page: word count, autosave, chapters, preview and focus mode.
(() => {
  const form = document.getElementById('editor');
  if (!form) return;
  const content = document.getElementById('content');
  const preview = document.getElementById('preview');
  const status = document.getElementById('save-status');
  const draftId = form.elements.draft_id;
  const fields = () => JSON.stringify([form.elements.title.value, form.elements.category.value, content.value]);

  let savedValue = fields();
  let timer = null;
  let saving = null;
  let leaving = false;

  function grow() {
    // Make the text box as tall as the story, so the page grows like paper.
    const position = window.scrollY;
    content.style.height = 'auto';
    content.style.height = `${content.scrollHeight}px`;
    window.scrollTo(window.scrollX, position);
  }

  function count() {
    const words = content.value.trim() ? content.value.trim().split(/\s+/).length : 0;
    const pages = Math.max(1, Math.ceil(content.value.length / 1600));
    document.getElementById('word-count').textContent = `${words} ${words === 1 ? 'word' : 'words'}`;
    document.getElementById('page-count').textContent = `· about ${pages} ${pages === 1 ? 'page' : 'pages'}`;
  }

  async function send(value) {
    status.textContent = 'Saving...';
    try {
      const response = await fetch('/write-book/autosave', {
        method: 'POST', body: new URLSearchParams(new FormData(form)), credentials: 'same-origin',
      });
      const result = await response.json().catch(() => ({}));
      if (!response.ok) throw new Error(result.error || 'Copy your text, then reload the page.');
      draftId.value = result.draft_id;
      window.history.replaceState(null, '', `/write-book/${result.draft_id}`);
      savedValue = value;
      status.textContent = `Draft saved at ${result.saved_at}`;
      return true;
    } catch (error) {
      status.textContent = `Not saved: ${error.message}`;
      return false;
    }
  }

  // Only one save runs at a time, so a new draft is not created twice.
  function autosave() {
    if (saving || leaving) return;
    const value = fields();
    if (value === savedValue) return;
    if (!form.elements.title.value.trim() && !content.value.trim()) return;
    saving = send(value).then((worked) => {
      saving = null;
      // Save again if the writer kept typing while this save was running.
      if (worked && !leaving && fields() !== savedValue) schedule();
    });
  }

  function schedule() {
    clearTimeout(timer);
    timer = setTimeout(autosave, 2000);
  }

  form.addEventListener('input', () => {
    count();
    grow();
    if (fields() !== savedValue) {
      status.textContent = 'Not saved yet';
      schedule();
    }
  });

  document.addEventListener('keydown', (event) => {
    if ((event.ctrlKey || event.metaKey) && event.key.toLowerCase() === 's') {
      event.preventDefault();
      clearTimeout(timer);
      autosave();
    }
  });

  let confirmed = false;
  form.addEventListener('submit', (event) => {
    const button = event.submitter;
    if (button && button.value === 'publish' && !confirmed) {
      confirmed = window.confirm('Publish this book? Everyone will see it in the catalog.');
      if (!confirmed) {
        event.preventDefault();
        return;
      }
    }
    clearTimeout(timer);
    leaving = true;
    if (saving) {
      // Wait for the running save to give us the draft ID, then send the form.
      event.preventDefault();
      saving.then(() => form.requestSubmit(button));
    }
  });

  window.addEventListener('beforeunload', (event) => {
    if (!leaving && fields() !== savedValue) event.preventDefault();
  });

  const addChapter = document.getElementById('add-chapter');
  addChapter.addEventListener('click', () => {
    const number = (content.value.match(/^Chapter \d+/gm) || []).length + 1;
    const before = content.value.slice(0, content.selectionStart);
    const gap = !before || before.endsWith('\n\n') ? '' : before.endsWith('\n') ? '\n' : '\n\n';
    content.setRangeText(`${gap}Chapter ${number}\n\n`, content.selectionStart, content.selectionEnd, 'end');
    content.focus();
    content.dispatchEvent(new Event('input', { bubbles: true }));
  });

  const previewButton = document.getElementById('toggle-preview');
  previewButton.addEventListener('click', () => {
    const show = preview.hidden;
    preview.textContent = content.value || 'Nothing to preview yet.';
    preview.hidden = !show;
    content.hidden = show;
    addChapter.disabled = show;
    previewButton.textContent = show ? 'Back to writing' : 'Preview';
    previewButton.setAttribute('aria-pressed', String(show));
    if (!show) grow();
  });

  const focusButton = document.getElementById('toggle-focus');
  focusButton.addEventListener('click', () => {
    const on = document.body.classList.toggle('focus-writing');
    focusButton.textContent = on ? 'Leave focus mode' : 'Focus mode';
    focusButton.setAttribute('aria-pressed', String(on));
  });

  // Publishing needs the story box to be visible, so the browser can point at it.
  document.getElementById('publish').addEventListener('click', () => {
    if (!preview.hidden) previewButton.click();
  });

  document.querySelector('.editor-tools').hidden = false;
  count();
  grow();
})();
