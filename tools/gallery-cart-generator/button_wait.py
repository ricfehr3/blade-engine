import RPi.GPIO as GPIO
from cli import center_screen_print

# Pin setup
BUTTON_GPIO = 26

# Setup GPIO
GPIO.setmode(GPIO.BCM)
GPIO.setup(BUTTON_GPIO, GPIO.IN, pull_up_down=GPIO.PUD_UP)  # use internal pull-up

def on_button_press():
    clear()
    center_screen_print(["Button pressed! Running script..."])
    time.sleep(1)
    make_a_cart()

# Register the button press event
GPIO.add_event_detect(BUTTON_GPIO, GPIO.FALLING, callback=on_button_press, bouncetime=300)

clear()
center_screen_print(["Waiting to start...", "Please insert a floppy disk and gba cart"])

try:
    while True:
        center_screen_print(["Button pressed! Running script..."])
        time.sleep(0.5)
except KeyboardInterrupt:
    print("Exiting...")
finally:
    GPIO.cleanup()

