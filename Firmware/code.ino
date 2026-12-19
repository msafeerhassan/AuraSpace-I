#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>

const int m1Pin = 25;
const int m2Pin = 26;
const int m3Pin = 27;
const int m4Pin = 32;

const int sdaPin = 21;
const int sclPin = 22;
const int mpuAddr = 0x68;

const uint32_t pwmFreq = 20000;
const uint8_t pwnRes = 8;
const int maxThrottle = 200;

const char* AP_SSID = "AuraSpace I";
const char* AP_PASS = "@ur@$p@ce";

const float kpRoll = 0.5f;
const float kpPitch = 0.5f;
const float kpYaw = 0.4f;

WebServer server(80);

bool armed = false;
int throttle = 0;
unsigned long lastCmdMs = 0;
const unsigned long failSafeMs = 1500;

float gxOff = 0, gyOff = 0, gzOff = 0;
float gx = 0, gy = 0, gz = 0;

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>AuraSpace I</title>
</head>
<body>
    <h2>AuraSpace I - Launchpad</h2>
    <p>State: <b id="st">Disarmed</b> | Throttle: <b id="tv">0</b></p>
    <input type="range" min="0" max="200" value="0" id="thr">
    <br>
    <button id="arm" onclick="setArm(1)">Arm</button>
    <button id="stop" onclick="eStop()">Stop</button>
    <script>
        let armed = 0;
        let thr = 0;
        const st = document.getElementById('st');
        const tv = document.getElementById('tv');
        const sl = document.getElementById('thr');

        function send(){
            fetch(`/cmd?t=${thr}&a=${armed}`).catch(()=>{});
        }
        function setArm(a) {
            armed = a;
            st.textContent = a?'Armed':'Disarmed';
            send();
        }
        function eStop(){
            armed = 0;
            thr = 0;
            sl.value = 0;
            tv.textContent = 0;
            st.textContent = "Disarmed";
            send();
        }

        sl.oninput = () => {
            thr = sl.value;
            tv.textContent = thr;
            send();
        };

        setInterval(()=> {
            if(armed) send();
        }, 300);
    </script>
</body>
</html>
)rawliteral";

void writeMotors(int m1, int m2, int m3, int m4) {
    ledcWrite(m1Pin, constrain(m1, 0, 255));
    ledcWrite(m2Pin, constrain(m2, 0, 255));
    ledcWrite(m3Pin, constrain(m3, 0, 255));
    ledcWrite(m4Pin, constrain(m4, 0, 255));
}

void stopMotors() {
    writeMotors(0, 0, 0, 0);
}

void mpuInit(){
    Wire.begin(sdaPin, sclPin);
    Wire.setClock(400000);

    Wire.beginTransmission(mpuAddr);
    Wire.write(0x6B);
    Wire.write(0x00);
    Wire.endTransmission(true);
    delay(100);

    long sx = 0;
    long sy = 0;
    long sz = 0;
    const int samples = 200;

    for (int i = 0; i < samples; i++)
    {
        Wire.beginTransmission(mpuAddr);
        Wire.write(0x43);
        Wire.endTransmission(false);
        Wire.requestFrom(mpuAddr, 6);
        if (Wire.available() == 6) {
            sx += (int16_t)(Wire.read() << 8 | Wire.read());
            sy += (int16_t)(Wire.read() << 8 | Wire.read());
            sz += (int16_t)(Wire.read() << 8 | Wire.read());
        }
        delay(3);
    }
    gxOff = sx / (float)samples;
    gyOff = sy / (float)samples;
    gzOff = sz / (float)samples;
}

void readGyro() {
    Wire.beginTransmission(mpuAddr);
    Wire.write(0x43);
    Wire.endTransmission(false);
    wire.requestFrom(mpuAddr, 6);
    if (Wire.available() == 6) {
        int16_t rx = (int16_t)(Wire.read() << 8 | Wire.read());
        int16_t ry = (int16_t)(Wire.read() << 8 | Wire.read());
        int16_t rz = (int16_t)(Wire.read() << 8 | Wire.read());

        gx = (rx - gxOff) / 131.0f;
        gy = (ry - gyOff) / 131.0f;
        gz = (rz - gzOff) / 131.0f;
    }
}

void handleCmd() {
    if (server.hasArg("t")) throttle = constrain(server.arg("t").toInt(),0,maxThrottle);
    if (server.hasArg("a")) armed = (server.arg("a").toInt() == 1);

    if (!armed) {
        throttle = 0;
        stopMotors();
    }

    lastCmdMs = millis();
    server.send(200, "text/plain", "OK");
}

void setup() {
    Serial.begin(115200);

    ledcAttach(m1Pin, pwmFreq, pwnRes);
    ledcAttach(m2Pin, pwmFreq, pwnRes);
    ledcAttach(m3Pin, pwmFreq, pwnRes);
    ledcAttach(m4Pin, pwmFreq, pwnRes);
    stopMotors();

    mpuInit();

    WiFi.softAP(AP_SSID, AP_PASS);
    Serial.print("AP IP: ");
    Serial.println(WiFi.softAPIP());

    server.on("/", []() {
        server.send(200, "text/html", INDEX_HTML);
    });
    server.on("/cmd", handleCmd);
    server.begin();
}

void loop() {
    server.handleClient();

    if(armed && (millis() - lastCmdMs > failSafeMs)) {
        armed = false;
        throttle = 0;
        stopMotors();
        Serial.println("Failsafe Triggered!");
    }

    readGyro();

    if (armed && throttle > 10) {
        float rollCorr = -gx * kpRoll;
        float pitchCorr = -gy * kpPitch;
        float yawCorr = -gz * kpYaw;

        int m1 = throttle + pitchCorr - rollCorr - yawCorr;
        int m2 = throttle + pitchCorr + rollCorr + yawCorr;
        int m3 = throttle - pitchCorr + rollCorr - yawCorr;
        int m4 = throttle - pitchCorr - rollCorr + yawCorr;

        writeMotors(m1, m2, m3, m4);
    } else {
        stopMotors();
    }

    delay(4);
}