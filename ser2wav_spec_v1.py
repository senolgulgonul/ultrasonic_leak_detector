import serial
import numpy as np
import wave
import struct

# Configuration
PORT = 'COM10'  # Update this to your serial port
BAUD_RATE = 921600
OUTPUT_FILE = "output.wav"
CHANNELS = 1
SAMPLE_WIDTH = 2  # 16-bit samples
SAMPLE_RATE = 62500
CHUNK_SIZE = 10240  # Number of samples to read at a time

def main():
    ser = serial.Serial(PORT, BAUD_RATE)
    buffer = []

    try:
        print("Recording... Press Ctrl+C to stop.")
        while True:
            # Read a chunk of audio data from the serial port
            data = ser.read(CHUNK_SIZE * SAMPLE_WIDTH)
            if not data:
                continue

            # Convert the raw data to 16-bit samples
            samples = np.frombuffer(data, dtype=np.int16)
            buffer.extend(samples)

    except KeyboardInterrupt:
        print("Recording stopped.")
    finally:
        ser.close()

        # Save the audio data to a WAV file
        buffer_array = np.asarray(buffer, dtype=np.int16)  # Convert buffer to an array of int16
        with wave.open(OUTPUT_FILE, "w") as wavefile:
            wavefile.setparams((CHANNELS, SAMPLE_WIDTH, SAMPLE_RATE, len(buffer_array), "NONE", "NONE"))
            wav_data = struct.pack("<" + ("h" * len(buffer_array)), *buffer_array)
            wavefile.writeframes(wav_data)

        print(f"Audio file '{OUTPUT_FILE}' saved.")

if __name__ == "__main__":
    main()