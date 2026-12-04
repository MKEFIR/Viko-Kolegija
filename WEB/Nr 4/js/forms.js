function Check_Name () {
    var msg = document. getElementById('feedback-name');
    var userName = document. getElementById('first-name');
    var name = userName.value;
    if (name === "") { 
    msg.textContent = 'Write your name.';
    } else if (name.match(/\d/)) {
    msg.textContent = "Name cannot contain numbers.";
    } else {
    msg.textContent = "";
    }
}
function Check_Surname () {
    var msg = document. getElementById('feedback-surname');
    var userSurname = document. getElementById('last-name');
    var surname = userSurname.value;
    if (surname === "") { 
    msg.textContent = 'Write your surname.';
    } else if (surname.match(/\d/)) {
    msg.textContent = "Surname cannot contain numbers.";
    } else {
    msg.textContent = "";
    }  
}
function Check_Phone () {
    var msg = document. getElementById('feedback-phone');
    var userPhone = document. getElementById('phone');
    var phone = userPhone.value;
    if (phone === "") { 
    msg.textContent = 'Write phone number.';
    } else if (phone.match(/\D/)) {
    msg.textContent = "Can't be letters in phone number.";
    } else {
    msg.textContent = "";
    }  
}
function Check_Email () {
    var msg = document. getElementById('feedback-email');
    var userEmail = document. getElementById('email');
    var email = userEmail.value;
    if (email === "") { 
    msg.textContent = 'Write email address.';
    const emailPattern = /^\S+@\S+\.\S+$/;
    } else if (email.match(emailPattern)) {
    msg.textContent = "Write a valid email address.";
    } else {
    msg.textContent = "";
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


