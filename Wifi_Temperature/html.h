const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
  <title>READ TEMPERATURE FROM CLIENT</title>
</head>
<body>
  <div> READ HUMIDITY VALUE FROM CLIENT </div>
  <div>Humidity: <span id="humidity">0</span>%</div>
  <div>Temperature (Celsius): <span id="tempC">0</span>&deg;C</div>
  <div>Temperature (Fahrenheit): <span id="tempF">0</span>&deg;F</div>

  <script>
    function getSensorData() {
      var xhr = new XMLHttpRequest();
      xhr.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          var data = this.responseText.split(';');
          document.getElementById("humidity").innerHTML = data[0];
          document.getElementById("tempC").innerHTML = data[1];
          document.getElementById("tempF").innerHTML = data[2];
        }
      };
      xhr.open("GET", "docdulieu");
      xhr.send();
    }

    setInterval(getSensorData, 1000);
  </script>
</body>
</html>
)=====";