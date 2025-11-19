from PIL import Image
import numpy as np

# 8x8 pixel pattern: 1 = white, 0 = black
pixels = [
    [0,0,0,0,0,1,1,1,1,1,1],
    [0,0,0,0,1,1,1,1,1,1,1],
    [0,0,0,1,1,0,1,1,1,1,1],
    [0,0,0,1,1,1,1,1,1,1,0],
    [0,0,0,1,1,1,1,1,1,0,0],
    [0,0,0,0,1,1,1,1,1,1,0],
    [0,0,0,0,1,1,1,1,1,1,1],
    [0,0,0,0,0,1,1,1,1,1,1],
]

rows = len(pixels)
cols = len(pixels[0])

# Create 8x8 RGB image
img = Image.new("RGB", (cols, rows), "black")

for y in range(rows):
    for x in range(cols):
        color = (255, 255, 255) if pixels[y][x] else (0, 0, 0)
        img.putpixel((x, y), color)

# Scale up for visibility
img = img.resize((cols, rows), Image.NEAREST)

img = img.transpose(Image.FLIP_LEFT_RIGHT)
img = img.transpose(Image.FLIP_TOP_BOTTOM)


# Save PNG
img.save("pacman.png")
print("Saved pacman.png")
