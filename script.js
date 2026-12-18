function studentLogin() {
    document.getElementById("loginForm").style.display = "block";
}

function adminLogin() {
    alert("Admin Login Coming Soon!");
}

function register() {
    alert("Student Registration Coming Soon!");
}

function loginStudent() {
    let id = document.getElementById("studentID").value;
    let password = document.getElementById("password").value;

    if (id === "" || password === "") {
        alert("Please fill all fields!");
    }
    else if (id === "1001" && password === "1234") {
        document.getElementById("loginForm").style.display = "none";
        document.getElementById("studentDashboard").style.display = "block";
    }
    else {
        alert("Invalid Student ID or Password!");
    }
}

function logout() {
    document.getElementById("studentDashboard").style.display = "none";
    document.getElementById("loginForm").style.display = "block";
}
