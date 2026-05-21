.PHONY: all criptografia esteganografia clean

all: criptografia esteganografia

criptografia:
	$(MAKE) -C trabalho-2-criptografia-rsa

esteganografia:
	$(MAKE) -C trabalho-3-esteganografia-lsb

clean:
	$(MAKE) -C trabalho-2-criptografia-rsa clean
	$(MAKE) -C trabalho-3-esteganografia-lsb clean
