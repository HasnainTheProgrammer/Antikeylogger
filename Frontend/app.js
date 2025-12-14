const api = (url, opts) => fetch(url, opts).then(r => r.json());

document.getElementById('scanBtn').onclick = async () => {
  const res = await api('/api/scan');
  if (!res.ok) return alert('Scan failed: ' + (res.error||JSON.stringify(res)));
  renderProcesses(res.procs || []);
};

document.getElementById('detectBtn').onclick = async () => {
  const res = await api('/api/detect');
  alert(res.msg || 'Detector started');
  setTimeout(loadAlerts, 1500);
};

document.getElementById('clearClipboardBtn').onclick = async () => {
  const res = await api('/api/clear_clipboard');
  if (res.ok) alert('Clipboard cleared');
  else alert('Failed to clear clipboard');
};

document.getElementById('secureBtn').onclick = async () => {
  const res = await api('/api/secure');
  alert(res.msg || 'Secure window launched');
};

async function loadAlerts() {
  const res = await api('/api/alerts');
  if (!res.ok) return;
  const list = document.getElementById('alertsList');
  list.innerHTML = '';
  (res.alerts || []).forEach(a => {
    const li = document.createElement('li');
    li.textContent = `${a.reason} — ${a.name || a.path} (pid:${a.pid})`;
    list.appendChild(li);
  });
  if (!res.alerts || res.alerts.length === 0) list.innerHTML = '<li>No suspicious activity detected</li>';
}

function renderProcesses(procs) {
  const tbody = document.querySelector('#procTable tbody');
  tbody.innerHTML = '';
  procs.forEach(p => {
    const tr = document.createElement('tr');
    tr.innerHTML = `<td>${p.pid}</td><td>${p.name}</td><td>${p.path}</td>
      <td><button class="kill" data-pid="${p.pid}">Kill</button></td>`;
    tbody.appendChild(tr);
  });

  document.querySelectorAll('.kill').forEach(b => {
    b.onclick = async e => {
      const pid = e.target.dataset.pid;
      if (!confirm('Kill process PID ' + pid + ' ?')) return;
      const res = await fetch('/api/kill', {
        method: 'POST',
        headers: { 'Content-Type':'application/json' },
        body: JSON.stringify({ pid: Number(pid) })
      }).then(r => r.json());
      if (res.ok) {
        alert('Kill command sent. Check outputs/alerts.json or scan again.');
      } else {
        alert('Kill failed: ' + (res.error || JSON.stringify(res)));
      }
    };
  });
}

// refresh alerts periodically
setInterval(loadAlerts, 5000);
loadAlerts();
