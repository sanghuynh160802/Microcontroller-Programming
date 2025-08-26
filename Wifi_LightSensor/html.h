const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
  <title>READ DISTANCE FROM CLIENT</title>
</head>
<body>
  <div> READ LIGHT VALUE FROM CLIENT </div>
  <div>Light value: <h1 id="result">0</h1> cm</div>

  <script>
    
    function getDistance() {
        var xhr = new XMLHttpRequest();
        xhr.onreadystatechange = function() {
            if (this.readyState == 4 && this.status == 200) {
                document.getElementById("result").innerHTML = this.responseText;
            }
        };
        xhr.open("GET", "docdulieu");
        xhr.send();
    }
    setInterval(getDistance, 1000);
  </script>
</body>
</html>

)=====";