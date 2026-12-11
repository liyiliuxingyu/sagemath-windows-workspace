G := SymmetricGroup(4);
S := StabChainImmutable(G);
Print("orbit=", S.orbit, "\n");
Print("gens=", Length(S.generators), "\n");
Print("transversal keys: ", RecNames(S.transversal), "\n");
ff := function ( S0 )
    local CosetsStabChain;
    CosetsStabChain := function(S)
        local cosets, new_coset, pnt, rep;
        if Length(S.generators) = 0 then
            cosets := [ [S.identity] ];
        else
            cosets := CosetsStabChain( S.stabilizer );
            new_coset := [];
            for pnt in S.orbit do
                rep := S.identity;
                while S.orbit[1] ^ rep <> pnt do
                    rep := LeftQuotient( S.transversal[pnt/rep], rep );
                od;
                Add( new_coset, rep );
            od;
            Add( cosets, new_coset );
        fi;
        return cosets;
    end;
    return CosetsStabChain(S0);
end;
res := ff(S);
Print("length=", Length(res), "\n");
Print("OK\n");
QUIT;
