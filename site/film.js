const viewer = document.querySelector('#viewer');
const film = viewer.querySelector('video');
const compare = document.querySelector('#compare');
const takes = document.querySelector('.comparison video');
const frame = document.querySelector('#frame');
const entries = document.querySelectorAll('.entries button');

entries.forEach((entry, i) => {
  entry.addEventListener('click', () => {
    entries.forEach(other => other.setAttribute('aria-pressed', String(other === entry)));
    frame.querySelectorAll('img').forEach((img, index) => { img.hidden = i !== index; });
    frame.dataset.start = entry.dataset.time;
    frame.href = 'film.mp4#t=' + entry.dataset.time;
  });
});

takes.controls = false;
compare.hidden = false;
compare.addEventListener('click', () => {
  compare.hidden = true;
  takes.controls = true;
  takes.focus();
  takes.play().catch(() => { /* Native controls allow a manual retry. */ });
});
takes.addEventListener('ended', () => {
  takes.controls = false;
  compare.hidden = false;
});

if (viewer.showModal) {
  document.querySelectorAll('a[data-start]').forEach(link => {
    link.addEventListener('click', event => {
      if (event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return;
      event.preventDefault();
      takes.pause();
      viewer.showModal();
      film.currentTime = Number(link.dataset.start);
      film.play().catch(() => { /* Leave native controls accessible. */ });
    });
  });
  viewer.addEventListener('close', () => film.pause());
  viewer.addEventListener('click', e => {
    if (e.target === viewer) viewer.close();
  });
}
