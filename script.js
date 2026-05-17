// ═══════════════════════════════════════════════════
//  TODO MINI GAME — script.js
//  Game logic: difficulty selection, task choices,
//  round progression, scoring, and result display.
// ═══════════════════════════════════════════════════

// ── Task pool (15 tasks per difficulty) ─────────────
const TASK_POOL = {
  easy: [
    "Drink a glass of water",
    "Stretch for 2 minutes",
    "Read 5 pages of a book",
    "Clean your desk",
    "Take a short walk outside",
    "Write down 3 things you're grateful for",
    "Do 10 jumping jacks",
    "Tidy up your room",
    "Reply to one pending message",
    "Make your bed",
    "Listen to a calming song",
    "Take 5 deep breaths",
    "Drink a cup of tea",
    "Step away from screens for 5 min",
    "Write a short journal entry"
  ],
  medium: [
    "Study for 20 minutes",
    "Solve 5 coding problems",
    "Meditate for 10 minutes",
    "Read 10 pages of a book",
    "Organize your files",
    "Complete one homework assignment",
    "Watch an educational video",
    "Review your weekly goals",
    "Practice a new skill for 15 min",
    "Summarize what you learned today",
    "Plan tomorrow's schedule",
    "Do 20 push-ups",
    "Solve a logic puzzle",
    "Write a 200-word reflection",
    "Learn 5 new vocabulary words"
  ],
  hard: [
    "Study for 45 minutes",
    "Solve 15 coding problems",
    "Workout for 30 minutes",
    "Write your assignment",
    "Complete a mini project",
    "Build a small program from scratch",
    "Revise an entire chapter",
    "Run 3 km without stopping",
    "Read and summarize a research paper",
    "Debug and fix a broken codebase",
    "Complete a timed mock test",
    "Write 500 words of creative writing",
    "Solve 5 algorithm challenges",
    "Record and review a self-study session",
    "Teach someone a concept you learned"
  ]
};

// ── Config per difficulty ────────────────────────────
const CONFIG = {
  easy:   { lives: 5, points: 10, winScore: 30 },
  medium: { lives: 4, points: 15, winScore: 50 },
  hard:   { lives: 3, points: 20, winScore: 70 }
};

const TOTAL_ROUNDS  = 5;   // Fixed 5 rounds per game
const CHOICES_COUNT = 3;   // How many options shown per round

// ── Game state ───────────────────────────────────────
let difficulty    = "easy";
let score         = 0;
let lives         = 5;
let currentRound  = 0;
let roundsDone    = 0;
let usedTaskIdxs  = [];    // tracks which tasks were already shown
let historyLog    = [];    // { task, status } per round

// ═══════════════════════════════════════════════════
//  SETUP
// ═══════════════════════════════════════════════════

/** Called when a difficulty button is clicked */
function selectDiff(btn) {
  document.querySelectorAll(".diff-btn").forEach(b => b.classList.remove("active"));
  btn.classList.add("active");
  difficulty = btn.dataset.diff;
}

/** Start the game after difficulty is chosen */
function startGame() {
  const cfg   = CONFIG[difficulty];
  score        = 0;
  lives        = cfg.lives;
  currentRound = 0;
  roundsDone   = 0;
  usedTaskIdxs = [];
  historyLog   = [];

  // Clear history UI
  document.getElementById("history-list").innerHTML = "";
  document.getElementById("history-wrap").classList.add("hidden");

  showScreen("game-screen");
  updateHUD();
  loadRound();
}

// ═══════════════════════════════════════════════════
//  ROUND LOGIC
// ═══════════════════════════════════════════════════

/** Pick N unique random tasks not yet used */
function pickTasks(n) {
  const pool    = TASK_POOL[difficulty];
  const indices = [];

  // Collect available indices
  const available = pool
    .map((_, i) => i)
    .filter(i => !usedTaskIdxs.includes(i));

  // Shuffle available
  const shuffled = available.sort(() => Math.random() - 0.5);

  // Pick first n
  return shuffled.slice(0, n);
}

/** Render the current round's task choices */
function loadRound() {
  currentRound++;
  updateRoundLabel();
  updateProgress();

  const taskIndices = pickTasks(CHOICES_COUNT);
  const pool        = TASK_POOL[difficulty];

  const choicesEl = document.getElementById("choices");
  choicesEl.innerHTML = "";

  taskIndices.forEach((taskIdx, i) => {
    const btn = document.createElement("button");
    btn.className = "choice-btn";
    btn.style.animationDelay = (i * 0.07) + "s";
    btn.innerHTML = `
      <span class="choice-num">${i + 1}</span>
      <span>${pool[taskIdx]}</span>
    `;
    btn.onclick = () => selectTask(taskIdx, btn);
    choicesEl.appendChild(btn);
  });
}

/** Called when player clicks a task option */
function selectTask(taskIdx, btn) {
  const pool = TASK_POOL[difficulty];

  // Mark task as used so it won't repeat
  usedTaskIdxs.push(taskIdx);

  // Visual feedback
  btn.classList.add("selected");
  disableChoices();

  // Update score
  score += CONFIG[difficulty].points;
  roundsDone++;

  // Add to history
  addHistory(pool[taskIdx], "done");
  updateHUD();

  // Advance after short delay (so player sees selection)
  setTimeout(() => {
    if (currentRound >= TOTAL_ROUNDS) {
      endGame();
    } else {
      loadRound();
    }
  }, 600);
}

/** Called when player clicks Skip */
function skipRound() {
  lives--;
  roundsDone++;

  // Pick the first available task label for history
  const pool = TASK_POOL[difficulty];
  const avail = pool
    .map((t, i) => ({ t, i }))
    .filter(x => !usedTaskIdxs.includes(x.i));
  const label = avail.length > 0 ? avail[0].t : "Round skipped";

  addHistory("Skipped round " + currentRound, "skip");
  updateHUD();

  if (lives <= 0) {
    endGame();
    return;
  }

  if (currentRound >= TOTAL_ROUNDS) {
    endGame();
    return;
  }

  loadRound();
}

// ═══════════════════════════════════════════════════
//  UI HELPERS
// ═══════════════════════════════════════════════════

function disableChoices() {
  document.querySelectorAll(".choice-btn").forEach(b => {
    b.style.pointerEvents = "none";
    b.style.opacity = b.classList.contains("selected") ? "1" : "0.4";
  });
}

function updateHUD() {
  document.getElementById("score").textContent = score;
  document.getElementById("lives").textContent = lives;
}

function updateRoundLabel() {
  document.getElementById("round-num").textContent = currentRound;
}

function updateProgress() {
  const pct = ((currentRound - 1) / TOTAL_ROUNDS) * 100;
  document.getElementById("progress-bar").style.width = pct + "%";
}

function addHistory(taskText, status) {
  historyLog.push({ taskText, status });

  const wrap = document.getElementById("history-wrap");
  const list = document.getElementById("history-list");
  wrap.classList.remove("hidden");

  const item = document.createElement("div");
  item.className = "history-item";
  item.innerHTML = `
    <span class="badge ${status === "done" ? "badge-done" : "badge-skip"}">
      ${status === "done" ? "Done" : "Skipped"}
    </span>
    <span>${taskText}</span>
  `;
  list.appendChild(item);
}

function showScreen(id) {
  document.querySelectorAll(".screen").forEach(s => s.classList.add("hidden"));
  document.getElementById(id).classList.remove("hidden");
}

// ═══════════════════════════════════════════════════
//  END GAME
// ═══════════════════════════════════════════════════

function endGame() {
  const winScore = CONFIG[difficulty].winScore;
  const won      = score >= winScore && lives > 0;

  document.getElementById("result-icon").textContent  = won ? "🎉" : "😢";
  document.getElementById("result-title").textContent = won ? "You Win!" : "Game Over";
  document.getElementById("result-sub").textContent   = won
    ? "Great job completing your tasks!"
    : "You didn't reach the target score. Try again!";

  document.getElementById("final-score").textContent  = score;
  document.getElementById("final-rounds").textContent = roundsDone;
  document.getElementById("final-lives").textContent  = Math.max(0, lives);

  // Fill progress bar to 100%
  document.getElementById("progress-bar").style.width = "100%";

  showScreen("result-screen");
}

function resetGame() {
  showScreen("setup-screen");
}
