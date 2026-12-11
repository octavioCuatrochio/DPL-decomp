	// Debug print helper: the PS2 build formats the varargs into a local 0x800-byte buffer and
	// discards it, so there is no observable effect.
	char buffer[0x800];
	buffer[0] = '\0';
	(void)s;
