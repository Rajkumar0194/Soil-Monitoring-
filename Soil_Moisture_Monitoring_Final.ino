#include "esp_bt.h"
#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>

// WIFI
#define WIFI_SSID "Thor"
#define WIFI_PASSWORD "        66"

// FIREBASE
#define API_KEY "AIzaSyCU-z6xdjovLnY4ELjsW0VBqV93Medtg9U"
#define DATABASE_URL "https://smart-soil-system-mt-default-rtdb.asia-southeast1.firebasedatabase.app/"

#define USER_EMAIL "test@test.com"
#define USER_PASSWORD "123456"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

AsyncWebServer server(80);

// SERIAL FROM UNO
HardwareSerial unoSerial(2);

// SENSOR VARIABLES
float temperature = 0;
float humidity = 0;
int moisture = 0;
int nitrogen = 0;
int phosphorus = 0;
int potassium = 0;
char color[10] = "Unknown";

char buffer[120];


// ---------------- DASHBOARD ----------------
const char dashboard[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Smart Soil Monitoring Dashboard</title>

<script src="https://cdn.jsdelivr.net/npm/chart.js"></script>

<style>
body{
font-family:Arial;
background:#f2f2f2;
text-align:center;
}

.container{
display:flex;
flex-wrap:wrap;
justify-content:center;
}

.card{
background:white;
margin:15px;
padding:20px;
width:300px;
border-radius:10px;
box-shadow:0 4px 10px rgba(0,0,0,0.2);
}

.value{
font-size:22px;
font-weight:bold;
margin-top:10px;
}

canvas{
max-width:260px;
}

#colorBlock{
height:80px;
border-radius:10px;
display:flex;
align-items:center;
justify-content:center;
font-size:22px;
color:white;
}

#recommend{
font-size:18px;
font-weight:bold;
color:#333;
}
</style>
</head>

<body>

<h1>NEXT-GEN PORTABLE SOIL HEALTH MONITOR USING  ARDUINO AND COLOUR SENSOR FOR DATA-DRIVEN AND IOT-READY FARMING</h1>

<div class="container">

<div class="card">
<h3>Soil Moisture</h3>
<canvas id="moistureGauge"></canvas>
<div class="value" id="moistVal">--</div>
</div>

<div class="card">
<h3>Temperature</h3>
<canvas id="tempGauge"></canvas>
<div class="value" id="tempVal">--</div>
</div>

<div class="card">
<h3>Humidity</h3>
<canvas id="humGauge"></canvas>
<div class="value" id="humVal">--</div>
</div>

<div class="card">
<h3>NPK Levels</h3>
<canvas id="npkChart"></canvas>
<div class="value">
N:<span id="nVal"></span> |
P:<span id="pVal"></span> |
K:<span id="kVal"></span>
</div>
</div>

<div class="card">
<h3>Detected Soil Color</h3>
<div id="colorBlock">UNKNOWN</div>
</div>

<div class="card">
<h3>AI Fertilizer Recommendation</h3>
<div id="recommend">Analyzing...</div>
</div>

</div>

<script>

// ---------- GAUGE ----------
function createGauge(id,max){

return new Chart(document.getElementById(id),{

type:'doughnut',

data:{
datasets:[{
data:[0,max],
backgroundColor:['green','#eee'],
borderWidth:0
}]
},

options:{
rotation:-90,
circumference:180,
cutout:'70%',
plugins:{legend:{display:false}}
}

});

}

var moistureGauge=createGauge("moistureGauge",100);
var tempGauge=createGauge("tempGauge",50);
var humGauge=createGauge("humGauge",100);

var npkChart=new Chart(document.getElementById("npkChart"),{
type:'bar',
data:{
labels:["Nitrogen","Phosphorus","Potassium"],
datasets:[{
data:[0,0,0],
backgroundColor:["green","blue","orange"]
}]
}
});

// ---------- UPDATE DASHBOARD ----------
function updateDashboard(){

fetch("/data")
.then(res=>res.json())
.then(data=>{

// Gauges
moistureGauge.data.datasets[0].data=[data.moist,100-data.moist];
moistureGauge.update();

tempGauge.data.datasets[0].data=[data.temp,50-data.temp];
tempGauge.update();

humGauge.data.datasets[0].data=[data.hum,100-data.hum];
humGauge.update();

// Show values
document.getElementById("moistVal").innerText = data.moist;
document.getElementById("tempVal").innerText = data.temp + " °C";
document.getElementById("humVal").innerText = data.hum + " %";

// NPK Graph + values
npkChart.data.datasets[0].data=[data.n,data.p,data.k];
npkChart.update();

document.getElementById("nVal").innerText=data.n;
document.getElementById("pVal").innerText=data.p;
document.getElementById("kVal").innerText=data.k;

// Color Block
var block=document.getElementById("colorBlock");
block.innerText=data.color;
block.style.backgroundColor=data.color.toLowerCase();

// AI recommendation
var rec="Soil Healthy";

if(data.n < 200)
rec="Add Nitrogen Fertilizer";
else if(data.p < 150)
rec="Add Phosphorus Fertilizer";
else if(data.k < 200)
rec="Add Potassium Fertilizer";

document.getElementById("recommend").innerText=rec;

});

}

setInterval(updateDashboard,2000);

</script>

</body>
</html>
)rawliteral";


// ---------- JSON API ----------
String getJSON(){

String json="{";

json+="\"temp\":"+String(temperature)+",";
json+="\"hum\":"+String(humidity)+",";
json+="\"moist\":"+String(moisture)+",";
json+="\"n\":"+String(nitrogen)+",";
json+="\"p\":"+String(phosphorus)+",";
json+="\"k\":"+String(potassium)+",";
json+="\"color\":\""+String(color)+"\"";

json+="}";

return json;
}


// ---------- CORE 0 : READ UNO ----------
void taskUNO(void *pv){

while(true){

if(unoSerial.available()){

int len=unoSerial.readBytesUntil('\n',buffer,sizeof(buffer));
buffer[len]='\0';

float t,h;
int m,n,p,k;
char c[10];

sscanf(buffer,"%f,%f,%d,%d,%d,%d,%s",&t,&h,&m,&n,&p,&k,c);

temperature=t;
humidity=h;
moisture=m;
nitrogen=n;
phosphorus=p;
potassium=k;
strcpy(color,c);

Serial.println(buffer);

}

vTaskDelay(10/portTICK_PERIOD_MS);
}
}


// ---------- CORE 1 : FIREBASE ----------
void taskFirebase(void *pv){

while(true){

Firebase.RTDB.setFloat(&fbdo,"/dht/temperature",temperature);
Firebase.RTDB.setFloat(&fbdo,"/dht/humidity",humidity);

Firebase.RTDB.setInt(&fbdo,"/soil/moisture",moisture);

Firebase.RTDB.setInt(&fbdo,"/npk/nitrogen",nitrogen);
Firebase.RTDB.setInt(&fbdo,"/npk/phosphorus",phosphorus);
Firebase.RTDB.setInt(&fbdo,"/npk/potassium",potassium);

Firebase.RTDB.setString(&fbdo,"/soil/color",color);

Serial.println("Firebase Updated");

vTaskDelay(10000/portTICK_PERIOD_MS);
}
}


void setup(){

Serial.begin(115200);
btStop();

// SERIAL FROM UNO
unoSerial.begin(9600,SERIAL_8N1,16,17);

// WIFI
WiFi.begin(WIFI_SSID,WIFI_PASSWORD);

while(WiFi.status()!=WL_CONNECTED){
delay(500);
Serial.print(".");
}

Serial.println("\nWiFi Connected");
Serial.println(WiFi.localIP());

// FIREBASE
config.api_key=API_KEY;
config.database_url=DATABASE_URL;

auth.user.email=USER_EMAIL;
auth.user.password=USER_PASSWORD;

Firebase.begin(&config,&auth);
Firebase.reconnectWiFi(true);

// WEB SERVER
server.on("/",HTTP_GET,[](AsyncWebServerRequest *request){
request->send_P(200,"text/html",dashboard);
});

server.on("/data",HTTP_GET,[](AsyncWebServerRequest *request){
request->send(200,"application/json",getJSON());
});

server.begin();

// TASKS
xTaskCreatePinnedToCore(taskUNO,"UNO",6000,NULL,1,NULL,0);
xTaskCreatePinnedToCore(taskFirebase,"Firebase",8000,NULL,1,NULL,1);

}

void loop(){}