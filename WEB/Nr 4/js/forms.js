function Check_Name () {
    var msg = document. getElementById('feedback-name');
    var userName = document. getElementById('first-name');
    var name = userName.value;
    if (name === "") { 
    msg.textContent = 'Įveskite vardą.';
    } else if (name.match(/\d/)) {
    msg.textContent = "Varde negali būti skaičių.";
    }  
}
function Check_Surname () {
    var msg = document. getElementById('feedback-name');
    var userName = document. getElementById('first-name');
    var name = userName.value;
    if (name === "") { 
    msg.textContent = 'Įveskite vardą.';
    } else if (name.match(/\d/)) {
    msg.textContent = "Varde negali būti skaičių.";
    }  
}
function Check_Name () {
    var msg = document. getElementById('feedback-name');
    var userName = document. getElementById('first-name');
    var name = userName.value;
    if (name === "") { 
    msg.textContent = 'Įveskite vardą.';
    } else if (name.match(/\d/)) {
    msg.textContent = "Varde negali būti skaičių.";
    }  
}
function Check_Name () {
    var msg = document. getElementById('feedback-name');
    var userName = document. getElementById('first-name');
    var name = userName.value;
    if (name === "") { 
    msg.textContent = 'Įveskite vardą.';
    } else if (name.match(/\d/)) {
    msg.textContent = "Varde negali būti skaičių.";
    }  
}
function Check_Name () {
    var msg = document. getElementById('feedback-name');
    var userName = document. getElementById('first-name');
    var name = userName.value;
    if (name === "") { 
    msg.textContent = 'Įveskite vardą.';
    } else if (name.match(/\d/)) {
    msg.textContent = "Varde negali būti skaičių.";
    }  
}


var elname = document.getElementById('first-name');
elname.onblur = Check_Name;
var elname = document.getElementById('last-name');
elname.onblur = Check_Surname;
var elname = document.getElementById('phone');
elname.onblur = Check_Phone;
var elname = document.getElementById('email');
elname.onblur = Check_Email;


