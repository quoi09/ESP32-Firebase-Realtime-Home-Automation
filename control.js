// Your web app's Firebase configuration
const firebaseConfig = {
    apiKey: "AIzaSyAnQEZqRLj0hWV--Vx0Yn9ezzr5YnqNsbY",
    authDomain: "tt-iot-c1161.firebaseapp.com",
    projectId: "tt-iot-c1161",
    storageBucket: "tt-iot-c1161.firebasestorage.app",
    messagingSenderId: "311133735036",
    appId: "1:311133735036:web:8421be48933969a32921f9"
  };
// Initialize Firebase
firebase.initializeApp(firebaseConfig);

// Initialize Realtime Database and get a reference to the service
const database = firebase.database();

//khai bao
const den01= document.getElementById("den01");
const switch01= document.getElementById("switch01");

const switch02= document.getElementById("switch02");
const den02= document.getElementById("den02");

const switch03= document.getElementById("switch03");
const den03= document.getElementById("den03");

const switch04= document.getElementById("switch04");
const den04= document.getElementById("den04");

// cap nhat du lieu tu firebase
const Temp= document.getElementById("nhietdo");
const Hum= document.getElementById("doam");
database.ref("/TT-IOT").on("value", function(snapshot) {
    let data = snapshot.val();

    Temp.innerHTML = data["Temp"];
    Hum.innerHTML = data["Hum"];

    if (switch01) {
        switch01.checked = data["Bulb01"] == 1;
    }
    if (den01) {
        den01.src = data["Bulb01"] == 1 ? "./pic/den_bat.png" : "./pic/den_tat.png";
    }

    if (switch02) {
        switch02.checked = data["Bulb02"] == 1;
    }
    if (den02) {
        den02.src = data["Bulb02"] == 1 ? "./pic/den_bat.png" : "./pic/den_tat.png";
    }

    if (switch03) {
        switch03.checked = data["Bulb03"] == 1;
    }
    if (den03) {
        den03.src = data["Bulb03"] == 1 ? "./pic/den_bat.png" : "./pic/den_tat.png";
    }

    if (switch04) {
        switch04.checked = data["Bulb04"] == 1;
    }
    if (den04) {
        den04.src = data["Bulb04"] == 1 ? "./pic/den_bat.png" : "./pic/den_tat.png";
    }
});

// Gửi dữ liệu khi người dùng thay đổi switch (đồng bộ từ web về Firebase)

if (switch01) {
    switch01.addEventListener("change", function() {
        const value = this.checked ? 1 : 0;
        database.ref("/TT-IOT").update({
            "Bulb01": value
        });
    });
}

if (switch02) {
    switch02.addEventListener("change", function() {
        const value = this.checked ? 1 : 0;
        database.ref("/TT-IOT").update({
            "Bulb02": value
        });
    });
}

if (switch03) {
    switch03.addEventListener("change", function() {
        const value = this.checked ? 1 : 0;
        database.ref("/TT-IOT").update({
            "Bulb03": value
        });
    });
}

if (switch04) {
    switch04.addEventListener("change", function() {
        const value = this.checked ? 1 : 0;
        database.ref("/TT-IOT").update({
            "Bulb04": value
        });
    });
}


//xu ly nut nhan cho den01
document.getElementById('switch01').addEventListener('change', function() {
    const den01 = document.getElementById('den01');
    if (this.checked) {
        den01.src = './pic/den_bat.png';  // Khi bật
    } else {
        den01.src = './pic/den_tat.png';  // Khi tắt
    }
});


//xu ly nut nhan cho den02
document.getElementById('switch02').addEventListener('change', function() {
    const den02 = document.getElementById('den02');
    if (this.checked) {
        den02.src = './pic/den_bat.png';
    } else {
        den02.src = './pic/den_tat.png';
    }
});

//xu ly nut nhan cho den03
document.getElementById('switch03').addEventListener('change', function() {
    const den03 = document.getElementById('den03');
    if (this.checked) {
        den03.src = './pic/den_bat.png';
    } else {
        den03.src = './pic/den_tat.png';
    }
});

//xu ly nut nhan cho den04
document.getElementById('switch04').addEventListener('change', function() {
    const den04 = document.getElementById('den04');
    if (this.checked) {
        den04.src = './pic/den_bat.png';
    } else {
        den04.src = './pic/den_tat.png';
    }
});