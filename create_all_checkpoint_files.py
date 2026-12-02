for i in range(1,256):
    with open('checkpoint_' + str(i) + '.txt', 'a') as f:
        f.write(str(i))
        f.write("0.0")