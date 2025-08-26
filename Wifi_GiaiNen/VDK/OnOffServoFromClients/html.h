const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
  <title>READ DISTANCE FROM CLIENT</title>
</head>
<body>
  <div> ON/OFF SERVO FROM CLIENT </div>
  <button id="button30">ON WITH 30 DEGREE</button><br>
  <button id="button90">ON WITH 90 DEGREE</button><br>
  <button id="button180">ON WITH 180 DEGREE</button><br>
  <button id="buttonOff">OFF SERVO</button>

  <script>
    var interval30;
    var interval90;
    var interval180;

    var button30 = document.getElementById("button30");
    var button90 = document.getElementById("button90");
    var button180 = document.getElementById("button180");
    var buttonOff = document.getElementById("buttonOff");
    button30.addEventListener("click", function() {
      interval30 = setInterval(function() 
      {
        var xhttp = new XMLHttpRequest();
        xhttp.open("GET", "/on30", true);
        xhttp.send();
      }, 1000);
      clearInterval(interval90);
      clearInterval(interval180);
    });

    button90.addEventListener("click", function() {
      interval90 = setInterval(function() 
      {
        var xhttp = new XMLHttpRequest();
        xhttp.open("GET", "/on90", true);
        xhttp.send();
      }, 1000);
      clearInterval(interval30);
      clearInterval(interval180);
    });

    button180.addEventListener("click", function() {
      interval180 = setInterval(function() 
      {
        var xhttp = new XMLHttpRequest();
        xhttp.open("GET", "/on180", true);
        xhttp.send();
      }, 1000);
      clearInterval(interval30);
      clearInterval(interval90);
    });

    buttonOff.addEventListener("click", function() {
      clearInterval(interval30);
      clearInterval(interval90);
      clearInterval(interval180);
      var xhttp = new XMLHttpRequest();
      xhttp.open("GET", "/off", true);
      xhttp.send();
    });
  </script>
</body>
</html>
)=====";