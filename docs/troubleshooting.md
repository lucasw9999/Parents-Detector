# Troubleshooting

## No buzzer sound
- Confirm buzzer type (active vs passive)
- Test DC HIGH/LOW
- Check polarity

## Button not working
- Remove delay() usage
- Use non-blocking debounce
- Confirm INPUT_PULLUP

## PIR always HIGH
- Wait for warm-up
- Reduce sensitivity
- Adjust delay pot

## Pi Zero GPIO not working
```bash
sudo apt install python3-rpi.gpio
```