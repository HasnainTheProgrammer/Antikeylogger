// server.js
// Usage: npm install express cors && node server.js
const express = require('express');
const cors = require('cors');
const { execFile, spawn } = require('child_process');
const path = require('path');
const fs = require('fs');

const app = express();
app.use(cors());
app.use(express.json());
const PORT = 3000;

const ROOT = path.join(__dirname, '..');
const BACKEND = path.join(ROOT, 'Backend');
const OUTPUTS = path.join(ROOT, 'Backend', 'outputs');

function fullExe(name) { return path.join(BACKEND, name); }

// Serve frontend static
app.use('/', express.static(path.join(ROOT, 'Frontend')));

// Run scanner and return processes.json
app.get('/api/scan', (req, res) => {
  const exe = fullExe('process_scanner.exe');
  execFile(exe, { cwd: BACKEND }, (err, stdout, stderr) => {
    if (err) return res.status(500).json({ ok:false, error: String(err), stderr });
    try {
      const procs = JSON.parse(fs.readFileSync(path.join(OUTPUTS,'processes.json'), 'utf8'));
      return res.json({ ok:true, procs });
    } catch (e) {
      return res.status(500).json({ ok:false, error: 'Cannot read processes.json', detail: String(e) });
    }
  });
});

// Start detector detached (won't block server). Keeps running until closed.
let detectorProcess = null;
app.get('/api/detect', (req, res) => {
  if (detectorProcess && !detectorProcess.killed) {
    return res.json({ ok:true, msg: 'Detector already running' });
  }
  const exe = fullExe('suspicious_detector.exe');
  // spawn detached so it keeps running
  detectorProcess = spawn(exe, {
    cwd: BACKEND,
    detached: true,
    stdio: 'ignore'
  });
  detectorProcess.unref();
  return res.json({ ok:true, msg: 'Detector started' });
});

// Return alerts
app.get('/api/alerts', (req, res) => {
  const p = path.join(OUTPUTS, 'alerts.json');
  if (!fs.existsSync(p)) return res.json({ ok:true, alerts: [] });
  try {
    const alerts = JSON.parse(fs.readFileSync(p, 'utf8') || '[]');
    return res.json({ ok:true, alerts });
  } catch (e) {
    return res.status(500).json({ ok:false, error: String(e) });
  }
});

// Kill process (POST to avoid accidental get)
app.post('/api/kill', (req, res) => {
  const pid = req.body && req.body.pid;
  if (!pid) return res.status(400).json({ ok:false, error: 'pid required in JSON body' });
  const exe = fullExe('protection_module.exe');
  execFile(exe, ['kill', String(pid)], { cwd: BACKEND }, (err, stdout, stderr) => {
    if (err) return res.status(500).json({ ok:false, error: String(err), stderr });
    return res.json({ ok:true, stdout: stdout ? stdout.toString() : '', stderr: stderr ? stderr.toString() : '' });
  });
});

// Clear clipboard
app.get('/api/clear_clipboard', (req, res) => {
  const exe = fullExe('protection_module.exe');
  execFile(exe, ['clear'], { cwd: BACKEND }, (err, stdout, stderr) => {
    if (err) return res.status(500).json({ ok:false, error: String(err) });
    return res.json({ ok:true });
  });
});

// Launch secure typing window (runs and blocks until closed)
app.get('/api/secure', (req, res) => {
  const exe = fullExe('protection_module.exe');
  // Launch without waiting (but we will wait for it to exit so response is meaningful)
  const p = execFile(exe, ['secure'], { cwd: BACKEND }, (err, stdout, stderr) => {
    // when closed, child exit triggers this
    // we do not send anything here because response already sent
  });
  return res.json({ ok:true, msg: 'Secure typing window launched (look at local machine)' });
});

app.listen(PORT, () => {
  console.log(`Server serving frontend at http://localhost:${PORT}`);
});
