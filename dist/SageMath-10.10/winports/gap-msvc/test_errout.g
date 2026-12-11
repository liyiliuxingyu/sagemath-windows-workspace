libgap_errout := "";;
Print("MUT=", IsMutable(libgap_errout), "\n");
Print("TYP=", TNAM_OBJ(libgap_errout), "\n");
Print("METHODS=", Length(MethodsOperation(OutputTextString, 2)), "\n");
MakeReadWriteGlobal("ERROR_OUTPUT");
ERROR_OUTPUT := OutputTextString(libgap_errout, false);
Print("ERROR_OUTPUT OK\n");
QUIT;
