// Connects the C++ (WebAssembly) library to the web page.
// Load order in index.html:
//   <script src="library-api.js"></script>   <- first (defines Module)
//   <script src="library.js"></script>       <- the compiled C++
//   <script src="Script.js"></script>

var cpp = {};          // wrapped C++ functions, ready after loading
var cppReady = false;

var Module = {
  onRuntimeInitialized: function () {
    cpp.addBook = Module.cwrap("addBook", "string", ["string", "string", "string", "number"]);
    cpp.getBooks = Module.cwrap("getBooks", "string", []);
    cpp.searchBook = Module.cwrap("searchBook", "string", ["number"]);
    cpp.updateBook = Module.cwrap("updateBook", "string", ["number", "string", "string", "string", "number"]);
    cpp.deleteBook = Module.cwrap("deleteBook", "string", ["number"]);
    cpp.registerMember = Module.cwrap("registerMember", "string", ["string", "string"]);
    cpp.getMembers = Module.cwrap("getMembers", "string", []);
    cpp.getLoans = Module.cwrap("getLoans", "string", []);
    cpp.borrowBook =Module.cwrap("borrowBook", "string", ["number", "number"]);
    cpp.returnBook = Module.cwrap("returnBook", "string", ["number", "number"]);
    cpp.exportData = Module.cwrap("exportData", "string", []);
    cpp.importData = Module.cwrap("importData", "string", ["string"]);

    // Load saved data (the C++ import does the parsing)
    try {
      var saved = localStorage.getItem("library_data");
      if (saved) cpp.importData(saved);
    } catch (e) {}

    cppReady = true;
    if (typeof onLibraryReady === "function") onLibraryReady();
  }
};

// Call after every change so data survives page refresh.
function saveLibrary() {
  try { localStorage.setItem("library_data", cpp.exportData()); } catch (e) {}
}

// Runs a C++ action, saves, and shows its OK/ERROR message.
function run(action, ...args) {
  if (!cppReady) { alert("Library is still loading..."); return ""; }
  var msg = cpp[action](...args);
  saveLibrary();
  return msg;
}
