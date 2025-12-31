from gpiozero import MotionSensor, LED, Button
from signal import pause
import time
import threading

# =====================
# GPIO assignments
# =====================
PIR_GPIO = 4        # PIR OUT -> GPIO4 (Pin 7)
LED_GPIO = 18       # LED -> GPIO18 (Pin 12)
BUZZ_GPIO = 17      # GPIO17 (Pin 11) -> 1k -> transistor base
BTN_GPIO = 27       # Button -> GPIO27 (Pin 13), other side to GND

# =====================
# Settings
# =====================
HOLD_SECONDS = 5          # LED stays on after last motion
CHIRP_SECONDS = 0.03      # very short chirp (lower = quieter)
BUZZ_FREQ = 2500          # used only if PWM supported
BUZZ_VOLUME = 0.06        # 0.03–0.10 recommended (lower = quieter)

# =====================
# Devices
# =====================
pir = MotionSensor(PIR_GPIO)
led = LED(LED_GPIO)
button = Button(BTN_GPIO, pull_up=True, bounce_time=0.05)

# ---------------------
# Buzzer: try PWM, else fall back to on/off
# ---------------------
_pwm_mode = False
try:
    from gpiozero import PWMOutputDevice
    buzzer = PWMOutputDevice(BUZZ_GPIO, frequency=BUZZ_FREQ)
    _pwm_mode = True
    print("✅ Buzzer mode: PWM (tone/volume supported)")
except Exception as e:
    # Covers PinPWMUnsupported (like your Pi Zero), and other backend issues
    from gpiozero import OutputDevice
    buzzer = OutputDevice(BUZZ_GPIO)
    _pwm_mode = False
    print(f"⚠️ Buzzer mode: ON/OFF fallback (no PWM). Reason: {type(e).__name__}")

# =====================
# State variables
# =====================
last_motion_time = 0.0
session_active = False
buzzed_this_session = False
sound_enabled = True

# =====================
# Functions
# =====================
def buzzer_off():
    if _pwm_mode:
        buzzer.value = 0
    else:
        buzzer.off()

def chirp():
    if _pwm_mode:
        buzzer.value = BUZZ_VOLUME
        time.sleep(CHIRP_SECONDS)
        buzzer.value = 0
    else:
        buzzer.on()
        time.sleep(CHIRP_SECONDS)
        buzzer.off()

def toggle_sound():
    global sound_enabled
    sound_enabled = not sound_enabled
    print("🔊 Sound ENABLED" if sound_enabled else "🔇 Sound MUTED")

button.when_pressed = toggle_sound

def on_motion():
    global last_motion_time, session_active, buzzed_this_session
    last_motion_time = time.time()

    # New "presence session" starts only when system is idle (LED off)
    if not session_active:
        session_active = True
        buzzed_this_session = False
        led.on()

        # One chirp per session only, and only if sound enabled
        if sound_enabled and not buzzed_this_session:
            chirp()
            buzzed_this_session = True

pir.when_motion = on_motion

def watchdog():
    global session_active, buzzed_this_session
    while True:
        if session_active and time.time() - last_motion_time >= HOLD_SECONDS:
            led.off()
            buzzer_off()
            session_active = False
            buzzed_this_session = False
        time.sleep(0.05)

threading.Thread(target=watchdog, daemon=True).start()

print("✅ System running")
print("• Motion → LED ON + single chirp (if sound enabled)")
print(f"• LED OFF after {HOLD_SECONDS}s no motion (re-arms system)")
print("• Button toggles sound ON/OFF (LED unaffected)")
pause()
