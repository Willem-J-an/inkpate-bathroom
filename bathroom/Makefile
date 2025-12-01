all: compile upload monitor

compile:
	arduino-cli compile
upload:
	arduino-cli upload --upload-property upload.speed=115200
monitor:
	arduino-cli monitor -c baudrate=115200
