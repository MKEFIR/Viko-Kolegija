function Check_Name () {
    var msg = document. getElementById('feedback-name');
    var userName = document. getElementById('first-name');
    var name = userName.value;
    if (name === "") { 
    msg.innerHTML= 'Write your name.';
    } else if (name.match(/\d/)) {
    msg.innerHTML = "Name cannot contain numbers.";
    } else {
    msg.innerHTML= "";
    }
}
function Check_Surname () {
    var msg = document. getElementById('feedback-surname');
    var userSurname = document. getElementById('last-name');
    var surname = userSurname.value;
    if (surname === "") { 
    msg.innerHTML = 'Write your surname.';
    } else if (surname.match(/\d/)) {
    msg.innerHTML = "Surname cannot contain numbers.";
    } else {
    msg.innerHTML = "";
    }  
}
function Check_Phone () {
    var msg = document. getElementById('feedback-phone');
    var userPhone = document. getElementById('phone');
    var phone = userPhone.value;
    if (phone === "" ) { 
    msg.innerHTML = 'Write a phone number.';
    } else if (phone.match(/[^0-9+\-() ]/)) {
    msg.innerHTML = "Can't be letters in phone number.";
    } else if (phone.match(/^(\+370|0)\d{8,15}$/)) {
    msg.innerHTML = "";
    } else if (phone.match(/^[^(\+370|0)]\d{8,15}$/)) {
    msg.innerHTML = "Invalid phone number format (+370/0).";
    }else if (phone.match(/^(\+370|0)\d{16,}$/)) {
    msg.innerHTML = "Too long phone number.";
    } else if (phone.match(/\+?\d/)) {
    msg.innerHTML = "";
    }
}
function Check_Email () {
    var msg = document. getElementById('feedback-email');
    var userEmail = document. getElementById('email');
    var email = userEmail.value;
    try {
        if (email === "") {throw "Write email address.";}
        if (email.match(/^[^\s@]+@{2,}[a-zA-Z]+\.[a-zA-Z]{2,3}$/i)) {throw "@ can be only one";}
        if (email.match(/^[\s@]+@{2,}[a-zA-Z]+\.[a-zA-Z]{2,3}$/i)) {throw "Cannot start with @";}
        if (email.match(/^[^\s@]+@[a-zA-Z]+\.[a-zA-Z]{4,}$/i)) {throw "example@terragroup.<span>...</span> Should contain 2-3 characters.";}
        if (email.match(/^[^\s@]+@[0-9]+\.[a-zA-Z]{2,3}$/i)) {throw "example@<span>.......</span>.com Should contain only leters.";}
        if (email.match(/^@[a-zA-Z]+\.[a-zA-Z]{2,3}$/i)) {throw "Missing part <span>.......</span>@terragropu.com.";}
        if (email.includes('..')) {throw "<span>.......</span>@terragropu.com. cannot contain consecutive dots.";}
        if (email.match(/^[^\s@]+@[a-zA-Z]+\.[a-zA-Z]{2,3}$/i)) {throw "";}
    }
    catch (error) {
    msg.innerHTML = error; 
    }
}
function Check_Subject () {
    var msg = document.getElementById('feedback-subject');
    var suject = document.getElementById('subject');
    var user = suject.value;
    if (user === "" ) { 
    msg.innerHTML = 'Write a subject';
    } else {
    msg.innerHTML = "";
    }  
}
function Check_Message () {
    var msg = document.getElementById('feedback-message');
    var message = document.getElementById('message');
    var user = message.value;
    if (user === "" ) { 
    msg.innerHTML = 'Write a message';
    } else {
    msg.innerHTML = "";
    }  
}
function Check_Age () {
    var msg = document.getElementById('feedback-age');
    var age = document.getElementById('age');
    var user = age.value;
    if (user === "" ) { 
    msg.innerHTML = 'Write a Age';
    } else {
    msg.innerHTML = "";
    }  
}
function Check_Univ () {
    var msg = document.getElementById('feedback-univ');
    var message = document.getElementByClass('Univ');
    var user = message.value;
    if (user === "" ) { 
    msg.innerHTML = 'Cannot be empty';
    } else {
    msg.innerHTML = "";
    }  
}
var elname = document.getElementById('first-name');
elname.onblur = Check_Name;
var elsurname = document.getElementById('last-name');
elsurname.onblur = Check_Surname;
var elphone = document.getElementById('phone');
elphone.onblur = Check_Phone;
var elemail = document.getElementById('email');
elemail.onblur = Check_Email;
var elesub = document.getElementById('subject');
elesub.onblur = Check_Subject;
var elemsg = document.getElementById('message');
elemsg.onblur = Check_Message;
var elage = document.getElementById('age');
elage.onblur = Check_Age;
var eluniv = document.getElementById('feedback-univ');
eluniv.onblur = Check_Univ;