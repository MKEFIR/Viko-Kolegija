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
    } else if (phone.match(/\D/)) {
    msg.innerHTML = "Can't be letters in phone number.";
    } else if (phone.match(/^\+?\d{8,15}$/)) {
    msg.innerHTML = "";
    }  
}/*
function Check_Email () {
    var msg = document. getElementById('feedback-email');
    var userEmail = document. getElementById('email');
    var email = userEmail.value;
    if (email === "") { 
    msg.innerHTML= 'Write email address.';
    const emailPattern = /^\S+@\S+\.\S+$/;
    } else if (email.match(emailPattern)) {
    msg.innerHTML = "Write a valid email address.";
    } else {
    msg.innerHTML= "";
    }  
}*/
function Check () {
    var msg = document.getElementById('feedback');
    var USER = document.getElementByClass('message');
    var user = USER.value;
    if (user === "" ) { 
    msg.innerHTML = 'Write a message';
    } else {
    msg.innerHTML = "";
    }  
}


function Check_Email () {
    var msg = document. getElementById('feedback-email');
    var userEmail = document. getElementById('email');
    var email = userEmail.value;
    try {
        if (email === "") {throw "Write email address.";}
        if (email.match(/^[^\s@]+@{2,}[^\s@]+\.[a-zA-Z]{2,3}$/i)) {throw "<span>@</span> can be only one";}
       // if (email.match(/^[^\s@]+@[^\s@]+\.[a-zA-Z]{4,}$/i)) {throw "Write a valid email address.";}
        if (email.match(/^[^\s@]+@[^\s@]+\.[a-zA-Z]{4,}$/i)) {throw "example@terragroup.<span>Error</span> Should contain 2-3 characters.";}
        if (email.match(/^[^\s@]+@[^\s@]+\.[a-zA-Z]{2,3}$/i)) {throw "";}
    }
    catch (error) {
    msg.innerHTML = error; 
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