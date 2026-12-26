#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>

const int m1Pin = 0;
const int m2Pin = 1;
const int m3Pin = 3;
const int m4Pin = 4;

const int sdaPin = 6;
const int sclPin = 7;
const int mpuAddr = 0x68;

const bool swapXY = false;
const int signX = 1;
const int signY = 1;
const int signZ = 1;

const uint32_t pwmFreq = 20000;
const uint8_t pwnRes = 8;
const int maxThrottle = 200;

const char* AP_SSID = "AuraSpace I";
const char* AP_PASS = "@ur@$p@ce";

const float maxAngle = 15.0f;
const float maxYawRate = 90.0f;
const float kpAngle = 4.0f;
const float kpRoll = 0.5f;
const float kpPitch = 0.5f;
const float kpYaw = 0.4f;
const float kiRate = 0.3f;
const float iLimit = 25.0f;
const float crashAngle = 60.0f;

WebServer server(80);

bool armed = false;
bool mpuOk = false;
int throttle = 0;
int rollCmd = 0;
int pitchCmd = 0;
int yawCmd = 0;
unsigned long lastCmdMs = 0;
const unsigned long failSafeMs = 1500;

float gxOff = 0;
float gyOff = 0;
float gzOff = 0;
float rollOff = 0;
float pitchOff = 0;
float gx = 0;
float gy = 0;
float gz = 0;
float rollAngle = 0;
float pitchAngle = 0;
float iRoll = 0;
float iPitch = 0;
float iYaw = 0;
unsigned long lastLoopUs = 0;
int mpuFails = 0;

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
    <p>Roll: <b id="ra">0</b>&deg; | Pitch: <b id="pa">0</b>&deg;</p>
    <button id="arm" onclick="setArm(1)">Arm</button>
    <button id="stop" onclick="eStop()">Stop</button>
    <p>Throttle (up / down)</p>
    <input type="range" min="0" max="200" value="0" id="thr">
    <p>Yaw (turn left / right)</p>
    <input type="range" value="0" min="-100" max="100" id="yaw">
    <p>Pitch (back / forward)</p>
    <input type="range" min="-100" max="100" value="0" id="pitch">
    <p>Roll (move left / right)</p>
    <input type="range" min="-100" max="100" value="0" id="roll">
    <br>
    <script>
        let armed = 0;
        let thr = 0;
        let roll = 0;
        let pitch = 0;
        let yaw = 0;
        let busy = false
        const st = document.getElementById('st');
        const tv = document.getElementById('tv');
        const sl = document.getElementById('thr');

        function send(force){
            if(busy && !force) return;
            busy = true;
            const sentArm = armed;
            fetch(`/cmd?t=${thr}&a=${armed}&r=${roll}&p=${pitch}&y=${yaw}`, {signal: AbortSignal.timeout(500)}).then(res => res.text()).then(txt => {
                const [a, r, p, ok] = txt.split(',');
                document.getElementById('ra').textContent = r;
                document.getElementById('pa').textContent = p;
                if(ok === '0') st.textContent = "MPU 6050 Not Found!";
                else if (sentArm == 1 && a === "0") {
                    disarm();
                    st.textContent = "Disarmed (keep it level, throttle 0)";
                }
                else if (a === "1") st.textContent = "Armed";
                else if (!armed && !st.textContent.startsWith('Disarmed'))
                st.textContent = 'Disarmed';
            }).catch(() => {}).finally(() => busy = false);
        }

        function disarm() {
            armed = 0;
            thr = 0;
            sl.value = 0;
            tv.textContent = 0;
            st.textContent = 'Disarmed';
        }
        function setArm(a) {
            if (a && thr != 0) {
                st.textContent = "Set throttle to 0 first.";
                return;
            }
            armed = a;
            send(true);
        }
        function eStop(){
            disarm();
            send(true);
        }

        sl.oninput = () => {
            thr = sl.value;
            tv.textContent = thr;
        };

        function spring(id, set) {
            const s = document.getElementById(id);
            s.oninput = () => set(Number(s.value));
            s.onchange = s.onpointerup = s.onpointercancel = s.ontouchend = () => {
                s.value = 0;
                set(0);
            };
        }

        spring('yaw', v => yaw = v);
        spring('pitch', v => pitch = v);
        spring('roll', v => roll = v);

        document.onvisibilitychange = () => {
            if (document.hidden) eStop();
        };

        setInterval(() => {
            send()
        }, 100);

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
    iRoll = iPitch = iYaw = 0;
}

void disarm() {
    armed = false;
    throttle = 0;
    stopMotors();
}

void mpuWrite(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(mpuAddr);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission(true);
}

bool readRaw(float &ax, float &ay, float &az, float &rx, float &ry, float &rz) {
    Wire.beginTransmission(mpuAddr);
    Wire.write(0x3B);
    if (Wire.endTransmission(false) != 0) return false;
    Wire.requestFrom(mpuAddr, 14);
    if (Wire.available() != 14) return false;

    int16_t v[7];
    for (int i = 0; i < 7; i++)
    {
        uint8_t hi = Wire.read();
        uint8_t lo = Wire.read();
        v[i] = (int16_t)(hi << 8 | lo);
    }

    ax = signX * (swapXY ? v[1] : v[0]);
    ay = signY * (swapXY ? v[0] : v[1]);
    az = signZ * v[2];
    rx = signX * (swapXY ? v[5] : v[4]);
    ry = signY * (swapXY ? v[4] : v[5]);
    rz = signZ * v[6];

    return true;
}

float accRoll(float ay, float az) {
    return atan2(ay, az) * RAD_TO_DEG;
}

float accPitch(float ax, float ay, float az) {
    return atan2(-ax, sqrt(ay * ay + az * az)) * RAD_TO_DEG;
}

void mpuInit(){
    Wire.begin(sdaPin, sclPin);
    Wire.setClock(400000);

    mpuWrite(0x6B, 0x00);
    delay(100);
    mpuWrite(0x1A, 0x03);
    mpuWrite(0x1B, 0x08);
    delay(100);

    float sx = 0;
    float sy = 0;
    float sz = 0;
    float sr = 0;
    float sp = 0;

    int good = 0;

    const int samples = 500;

    for (int i = 0; i < samples; i++)
    {
        float ax, ay, az, rx, ry, rz;
        if (readRaw(ax, ay, az, rx, ry, rz)) {
            sx += rx;
            sy += ry;
            sz += rz;
            sr += accRoll(ay, az);
            sp += accPitch(ax, ay, az);
            good++;
        }
        delay(3);
    }

    mpuOk = good > samples / 2;
    if(!mpuOk) return;

    gxOff = sx / good;
    gyOff = sy / good;
    gzOff = sz / good;
    rollOff = sr / good;
    pitchOff = sp / good;
}

void updateAttitude(float dt) {
    float ax, ay, az, rx, ry, rz;
    if (!readRaw(ax, ay, az, rx, ry, rz)) {
        if (++mpuFails > 20) disarm();
        return;
    }

    mpuFails = 0;

    gx = (rx - gxOff) / 65.5f;
    gy = (ry - gyOff) / 65.5f;
    gz = -(rz - gzOff) / 65.5f;

    rollAngle = 0.98f * (rollAngle + gx * dt) + 0.02f * (accRoll(ay, az) - rollOff);
    pitchAngle = 0.98f * (pitchAngle + gy * dt) + 0.02f * (accPitch(ax, ay, az) - pitchOff);
}

float ratePid(float error, float &integral, float kp, float dt) {
    integral = constrain(integral + error * kiRate * dt, -iLimit, iLimit);
    return kp * error + integral;
}

void handleCmd() {
    int t = throttle;
    if (server.hasArg("t")) t = constrain(server.arg("t").toInt(),0,maxThrottle);
    if (server.hasArg("r")) rollCmd = constrain(server.arg("r").toInt(),-100,100);
    if (server.hasArg("p")) pitchCmd = constrain(server.arg("p").toInt(),-100,100);
    if (server.hasArg("y")) yawCmd = constrain(server.arg("y").toInt(),-100,100);

    if (server.hasArg("a")) {
        if (server.arg("a").toInt() != 1) {
            disarm();
        }
        else if (!armed && t == 0 && mpuOk && fabs(rollAngle) < 20 && fabs(pitchAngle) < 20) {
            armed = true;
        }
    }

    throttle = armed ? t : 0;

    lastCmdMs = millis();
    char reply[32];
    snprintf(reply, sizeof(reply), "%d,%d,%d,%d", armed, (int)rollAngle, (int)pitchAngle, mpuOk);

    server.send(200, "text/plain", reply);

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
    WiFi.setTxPower(WIFI_POWER_8_5dBm);
    Serial.print("AP IP: ");
    Serial.println(WiFi.softAPIP());

    server.on("/", []() {
        server.send(200, "text/html", INDEX_HTML);
    });
    server.on("/cmd", handleCmd);
    server.begin();
    lastLoopUs = micros();
}

void loop() {
    server.handleClient();

    if(armed && (millis() - lastCmdMs > failSafeMs)) {
        disarm();
        Serial.println("Failsafe Triggered!");
    }

    unsigned long now = micros();
    float dt = constrain((now - lastLoopUs) / 1000000.0f, 0.001f, 0.05f);
    lastLoopUs = now;

    if (mpuOk) updateAttitude(dt);

    if (armed && (fabs(rollAngle) > crashAngle || fabs(pitchAngle) > crashAngle)) {
        disarm();
    }

    if (armed && throttle > 10) {
        float rollRate = kpAngle * (rollCmd / 100.0f * maxAngle - rollAngle);
        float pitchRate = kpAngle * (pitchCmd / 100.0f * maxAngle - pitchAngle);
        float yawRate = yawCmd / 100.0f * maxYawRate;

        float roll = ratePid(rollRate - gx, iRoll, kpRoll, dt);
        float pitch = ratePid(pitchRate - gy, iPitch, kpPitch, dt);
        float yaw = ratePid(yawRate - gz, iYaw, kpYaw, dt);

        int m1 = throttle + roll - pitch - yaw;
        int m2 = throttle - roll - pitch + yaw;
        int m3 = throttle - roll + pitch - yaw;
        int m4 = throttle + roll + pitch + yaw;

        writeMotors(m1, m2, m3, m4);
    } else {
        stopMotors();
    }

    delay(4);
}