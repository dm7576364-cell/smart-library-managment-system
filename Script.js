// BDU Smart Library - page logic.
// The library data/rules (books, members, loans) are handled by the C++
// code (library.wasm). This file only shows pages and calls C++ via run().

// ---- Admin account (change these!) ----
var ADMIN_USER = "admin";
var ADMIN_PASS = "admin123";

var currentMemberId = null;
var VIEWS = ["home", "loginForm", "adminLoginForm", "registerForm",
             "studentDashboard", "adminDashboard"];

// ---------- helpers ----------
function $(id) { return document.getElementById(id); }

function esc(s) {
  return String(s).replace(/[&<>"']/g, function (c) {
    return { "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c];
  });
}

function show(view) {
  VIEWS.forEach(function (v) { $(v).style.display = (v === view) ? "block" : "none"; });
  if (view !== "home") $("status").textContent = "";
}

function say(msg) {
  var el = $("status");
  el.textContent = msg.replace(/^(OK|ERROR):\s*/, "");
  el.className = "status " + (msg.indexOf("OK:") === 0 ? "ok" : "error");
}

function ready() {
  if (!cppReady) { alert("Library is still loading, please try again in a moment."); return false; }
  return true;
}

function getBooks()   { return JSON.parse(cpp.getBooks()); }
function getMembers() { return JSON.parse(cpp.getMembers()); }
function getLoans()   { return JSON.parse(cpp.getLoans()); }

function bookTitleById(id) {
  var b = getBooks().filter(function (x) { return x.id === id; })[0];
  return b ? b.title : "(deleted)";
}

function memberNameById(id) {
  var m = getMembers().filter(function (x) { return x.id === id; })[0];
  return m ? m.name : "(unknown)";
}

function matches(b, q) {
  q = q.trim().toLowerCase();
  if (!q) return true;
  return String(b.id).indexOf(q) !== -1 ||
         b.title.toLowerCase().indexOf(q) !== -1 ||
         b.author.toLowerCase().indexOf(q) !== -1 ||
         b.category.toLowerCase().indexOf(q) !== -1;
}

// Student passwords are stored in this browser (member ID -> password).
function getPasswords() {
  try { return JSON.parse(localStorage.getItem("library_passwords") || "{}"); }
  catch (e) { return {}; }
}
function setPassword(id, pass) {
  var p = getPasswords();
  p[id] = pass;
  try { localStorage.setItem("library_passwords", JSON.stringify(p)); } catch (e) {}
}

// ---------- home buttons ----------
function studentLogin() { show("loginForm"); }
function adminLogin()   { show("adminLoginForm"); }
function register()     { show("registerForm"); }

// ---------- registration ----------
function registerStudent() {
  if (!ready()) return;
  var name = $("regName").value.trim();
  var phone = $("regPhone").value.trim();
  var pass = $("regPass").value;
  if (!name || !pass) { show("registerForm"); say("ERROR: Name and password are required."); return; }

  var msg = run("registerMember", name, phone);
  if (msg.indexOf("OK:") === 0) {
    var id = parseInt(msg.split("Member ID:")[1], 10);
    setPassword(id, pass);
    $("regName").value = ""; $("regPhone").value = ""; $("regPass").value = "";
    show("loginForm");
    say("OK: Registered! Your Student ID is " + id + ". Use it to log in.");
  } else {
    say(msg);
  }
}

// ---------- student ----------
function loginStudent() {
  if (!ready()) return;
  var id = parseInt($("studentID").value, 10);
  var pass = $("password").value;
  var member = getMembers().filter(function (m) { return m.id === id; })[0];

  if (!member || getPasswords()[id] !== pass) {
    say("ERROR: Wrong Student ID or password.");
    return;
  }
  currentMemberId = id;
  $("studentID").value = ""; $("password").value = "";
  $("studentWelcome").textContent = "Welcome, " + member.name + " (ID " + id + ")";
  show("studentDashboard");
  renderStudent();
}

function renderStudent() {
  renderStudentBooks();
  renderMyLoans();
}

function renderStudentBooks() {
  var q = $("studentSearch").value;
  var rows = getBooks().filter(function (b) { return matches(b, q); });
  var h = "<tr><th>ID</th><th>Title</th><th>Author</th><th>Category</th><th>Available</th><th></th></tr>";
  rows.forEach(function (b) {
    h += "<tr><td>" + b.id + "</td><td>" + esc(b.title) + "</td><td>" + esc(b.author) +
         "</td><td>" + esc(b.category) + "</td><td>" + b.available + " / " + b.quantity + "</td><td>" +
         (b.available > 0
           ? "<button class='small' onclick='studentBorrow(" + b.id + ")'>Borrow</button>"
           : "Not available") + "</td></tr>";
  });
  $("studentBooks").innerHTML = rows.length ? h : "<tr><td class='empty'>No books found.</td></tr>";
}

function renderMyLoans() {
  var mine = getLoans().filter(function (l) { return l.memberID === currentMemberId; });
  var h = "<tr><th>Book ID</th><th>Title</th><th></th></tr>";
  mine.forEach(function (l) {
    h += "<tr><td>" + l.bookID + "</td><td>" + esc(bookTitleById(l.bookID)) +
         "</td><td><button class='small secondary' onclick='studentReturn(" + l.bookID + ")'>Return</button></td></tr>";
  });
  $("myLoans").innerHTML = mine.length ? h : "<tr><td class='empty'>You have no borrowed books.</td></tr>";
}

function studentBorrow(bookId) {
  say(run("borrowBook", bookId, currentMemberId));
  renderStudent();
}

function studentReturn(bookId) {
  say(run("returnBook", bookId, currentMemberId));
  renderStudent();
}

// ---------- admin ----------
function loginAdmin() {
  if (!ready()) return;
  if ($("adminUser").value === ADMIN_USER && $("adminPass").value === ADMIN_PASS) {
    $("adminUser").value = ""; $("adminPass").value = "";
    show("adminDashboard");
    showTab("tabBooks");
    renderAdmin();
  } else {
    say("ERROR: Wrong admin username or password.");
  }
}

function showTab(id) {
  ["tabBooks", "tabMembers", "tabLoans"].forEach(function (t) {
    $(t).style.display = (t === id) ? "block" : "none";
  });
  renderAdmin();
}

function renderAdmin() {
  renderAdminBooks();
  renderAdminMembers();
  renderAdminLoans();
}

function renderAdminBooks() {
  var q = $("adminSearch").value;
  var rows = getBooks().filter(function (b) { return matches(b, q); });
  var h = "<tr><th>ID</th><th>Title</th><th>Author</th><th>Category</th><th>Qty</th><th>Available</th><th></th></tr>";
  rows.forEach(function (b) {
    h += "<tr><td>" + b.id + "</td><td>" + esc(b.title) + "</td><td>" + esc(b.author) +
         "</td><td>" + esc(b.category) + "</td><td>" + b.quantity + "</td><td>" + b.available +
         "</td><td><button class='small' onclick='editBook(" + b.id + ")'>Edit</button>" +
         "<button class='small danger' onclick='removeBook(" + b.id + ")'>Delete</button></td></tr>";
  });
  $("adminBooks").innerHTML = rows.length ? h : "<tr><td class='empty'>No books found.</td></tr>";
}

function renderAdminMembers() {
  var rows = getMembers();
  var h = "<tr><th>ID</th><th>Name</th><th>Phone</th></tr>";
  rows.forEach(function (m) {
    h += "<tr><td>" + m.id + "</td><td>" + esc(m.name) + "</td><td>" + esc(m.phone) + "</td></tr>";
  });
  $("adminMembers").innerHTML = rows.length ? h : "<tr><td class='empty'>No members registered.</td></tr>";
}

function renderAdminLoans() {
  var rows = getLoans();
  var h = "<tr><th>Book</th><th>Member</th></tr>";
  rows.forEach(function (l) {
    h += "<tr><td>" + l.bookID + " - " + esc(bookTitleById(l.bookID)) + "</td><td>" +
         l.memberID + " - " + esc(memberNameById(l.memberID)) + "</td></tr>";
  });
  $("adminLoans").innerHTML = rows.length ? h : "<tr><td class='empty'>No active loans.</td></tr>";
}

function saveBook() {
  var id = $("editBookId").value;
  var title = $("bookTitle").value.trim();
  var author = $("bookAuthor").value.trim();
  var category = $("bookCategory").value.trim();
  var qty = parseInt($("bookQty").value, 10) || 0;

  var msg = id
    ? run("updateBook", parseInt(id, 10), title, author, category, qty)
    : run("addBook", title, author, category, qty);

  say(msg);
  if (msg.indexOf("OK:") === 0) resetBookForm();
  renderAdmin();
}

function editBook(id) {
  var b = getBooks().filter(function (x) { return x.id === id; })[0];
  if (!b) return;
  $("editBookId").value = b.id;
  $("bookTitle").value = b.title;
  $("bookAuthor").value = b.author;
  $("bookCategory").value = b.category;
  $("bookQty").value = b.quantity;
  $("bookFormTitle").textContent = "Edit Book (ID " + b.id + ")";
  window.scrollTo(0, 0);
}

function resetBookForm() {
  $("editBookId").value = "";
  $("bookTitle").value = ""; $("bookAuthor").value = "";
  $("bookCategory").value = ""; $("bookQty").value = "";
  $("bookFormTitle").textContent = "Add Book";
}

function removeBook(id) {
  if (!confirm("Delete book " + id + "?")) return;
  say(run("deleteBook", id));
  renderAdmin();
}

function adminBorrow() {
  say(run("borrowBook", parseInt($("loanBookId").value, 10) || 0, parseInt($("loanMemberId").value, 10) || 0));
  renderAdmin();
}

function adminReturn() {
  say(run("returnBook", parseInt($("loanBookId").value, 10) || 0, parseInt($("loanMemberId").value, 10) || 0));
  renderAdmin();
}

// ---------- logout ----------
function logout() {
  currentMemberId = null;
  show("home");
}
