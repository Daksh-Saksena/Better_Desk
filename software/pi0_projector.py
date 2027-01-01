import socket
import struct
import pygame 
import io
Port = 67 #change later
W , H = 800 , 400 # Size of LCD
pygame.init()
screen = pygame.display.set_mode((W,H) , pygame.FULLSCREEN)
pygame.mouse.set_visible(False) # hide cursor
while True:
    print("waint")
    server = socket.socket(Port)
    server.setsockopt(socket.SOL_SOCKET , socket.SO_REUSEADDR , 1)
    server.bind(("0.0.0.0" , Port))
    server.listen(1)


    # OMG IM AN IDIOT , i forgot to define conn , mb

    conn, addr = server.accept()
    print("connected" , addr )

    try:
        while True:
            # getting img size
            data = b""
            while len(data) < 4:
                part = conn.recv( 4 - len(data))
                if not part:
                    raise ConnectionError
                data += part
            size = struct.unpack("!I" , data)[0]

            if size > 10_000_000:
                raise ValueError("img to big, eshant ik this u trying to break it")
             # receiving img
            data = b""
            while len(data) < size:
                part = conn.recv(size - len(data))
                if not part:
                    raise ConnectionError
                data += part
            img = pygame.image.load(io.BytesIO(data))
            img = pygame.transform.scale(img, (W, H))
            screen.blit(img, (0,0))
            pygame.display.flip()
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    raise SystemExit
    except (ConnectionError, OSError, ValueError) as e:
        print("dced:" , e )
    finally:
        conn.close()
        server.close()