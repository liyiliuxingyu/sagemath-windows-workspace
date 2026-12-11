r := CALL_WITH_CATCH(function() Error("boom"); end, []);;
Print("CWC-OK ", r, "\n");
1+1;
QUIT;
