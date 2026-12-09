/* Copyright (C) 2000  The PARI group.

This file is part of the PARI/GP package.

PARI/GP is free software; you can redistribute it and/or modify it under the
terms of the GNU General Public License as published by the Free Software
Foundation; either version 2 of the License, or (at your option) any later
version. It is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY WHATSOEVER.

Check the License for details. You should have received a copy of it, along
with the package; see the file 'COPYING'. If not, write to the Free Software
Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA. */

/* For compatibility with older PARI versions */
#define nfinitall nfinit0
#define nbessel ybessel
#define ZXX_to_Kronecker RgXX_to_Kronecker
#define ZXX_to_Kronecker_spec RgXX_to_Kronecker_spec
#define perf qfperfection
#define rootpadic polrootspadic
#define rootsof1 nfrootsof1
#define rootsof1_kannan nfrootsof1
#define hash_str2 hash_str
#define Strtex strtex
#define Strprintf strprintf
#define Strchr pari_strchr
#define Strexpand strexpand
#define LOG2 M_LN2
#define truecoeff truecoef
#define polcoeff0 polcoef
#define polcoeff_i polcoef_i
#define factorcantor0 factormod0
#define factcantor factmod
#define matsolvemod0 matsolvemod
#define rootmod2 polrootsmod
#define rootmod polrootsmod
#define resultant_all RgX_resultant_all
#define vecbinome vecbinomial
#define Xadic_lindep lindep_Xadic
#define padic_lindep lindep_padic
#define ZM_ker_ratlift ZM_ker
#define keri ZM_ker
/* Following obsoleted in 2.16.* (2024) */
#define ZX_compositum_disjoint ZX_composedsum
/* Following obsoleted in 2.9.* (2016) */
#define absi_factor absZ_factor
#define absi_factor_limit absZ_factor_limit
#define absi_cmp abscmpii
#define absr_cmp abscmprr
#define absi_equal absequalii
#define anell ellan
#define anellsmall ellanQ_zv
#define leading_term leading_coeff
#define constant_term constant_coeff
#define concat gconcat
#define concat1 gconcat1
#define mathell ellheightmatrix
#define ghell ellheight

/* Following obsoleted in 2.7.* (2014) */
#define mpexp1 mpexpm1
#define ggamd ggammah
#define gach gacosh
#define gash gasinh
#define gath gatanh
#define gch gcosh
#define gsh gsinh
#define gth gtanh
#define recip serreverse
#define gcmpX gequalX
#define ZM_hnfremdiv ZM_hnfdivrem
#define rnfidealhermite rnfidealhnf
#define rnfelementabstorel rnfeltabstorel
#define rnfelementreltoabs rnfeltreltoabs
#define rnfelementdown rnfeltdown
#define rnfelementup rnfeltup
#define exp_Ir expIr
#define vecbezout gcdext0
#define vecbezoutres polresultantext
#define init_primepointer init_primepointer_geq
#define ellap0(e,p,flag) ellap(e,p)
#define apell2(e,p) ellap(e,p)
#define geulerphi eulerphi
#define numbdiv numdiv
#define gnumbdiv numdiv
#define gsumdivk sumdivk
#define gnextprime nextprime
#define gprecprime precprime
#define leftright_pow_fold gen_pow_fold
#define leftright_pow_u_fold gen_powu_fold
#define subell ellsub
#define addell elladd
#define powell ellmul
#define ggval gvaluation
#define stackmalloc stack_malloc
#define listcreate mklist

/* Following obsoleted in 2.5.* (2011) */
#define fprintferr err_printf
#define msgTIMER timer_printf
#define TIMER timer_delay
#define TIMERread timer_get
#define TIMERstart timer_start
#define rnfinitalg rnfinit
#define ordell ellordinate
#define gcmp0 gequal0
#define gcmp1 gequal1
#define gcmp_1 gequalm1
#define nfsmith nfsnf
#define certifybuchall bnfcertify
#define greffe(x,y,z) (RgX_to_ser(x,y))
#define newbloc newblock
#define killbloc killblock
#define taille2 gsizebyte
#define taille gsizeword
#define polymodrecip modreverse
#define primedec idealprimedec
#define initalg nfinit
#define initalgred nfinitred
#define initalgred2 nfinitred2
#define initell ellinit
#define smallinitell smallellinit
#define isunit bnfisunit
#define zideallog ideallog
#define ideallllred idealred0
#define ideal_two_elt idealtwoelt
#define ideal_two_elt2 idealtwoelt2
#define ideal_two_elt0 idealtwoelt0
#define gregula quadregulator
#define gfundunit quadunit
#define minideal(x,y,z,t) idealmin(x,y,z)
#define idealhermite idealhnf
#define srgcd(x) RgX_gcd(x)
#define discf(x) nfdisc(x)
#define discsr(x) poldisc0((x),-1)
#define factorpadic4 factorpadic
#define smith2 smithall
#define gsmith2 gsmithall
#define derivpol RgX_deriv
#define gpmalloc pari_malloc
#define gprealloc pari_realloc
#define gpfree pari_free
#define pariprintf pari_printf
#define pariputc pari_putc
#define pariputs pari_puts
#define pariflush pari_flush

/* Following deprecated for a long long time now, obsoleted in 2.3.* (2007) */
#ifdef PARI_OLD_NAMES
#define apell ellap
#define gscalsmat scalarmat_s
#define sqred qfgaussred
#define signat qfsign
#define infile pari_infile
#define errfile pari_errfile
#define logfile pari_logfile
#define voir dbgGEN
#define pointch ellchangepoint
#define coordch ellchangecurve
#define Flx_rand random_Flx
#define FpX_rand random_FpX
#define galois polgalois
#define sindexlexsort indexlexsort
#define sindexsort indexsort
#define sindexrank indexrank
#define decomp Z_factor
#define gmodulcp gmodulo
#define forcecopy gcopy
#define lseriesell elllseries
#define uissquarerem uissquareall
#define Z_issquarerem Z_issquareall
#define gissquarerem gissquareall
#define gcarrecomplet gissquareall
#define gcarreparfait gissquare
#define rnfhermitebasis rnfhnfbasis
#define wf weberf
#define wf1 weberf1
#define wf2 weberf2
#define coefs_to_col mkcoln
#define coefs_to_int mkintn
#define coefs_to_pol mkpoln
#define coefs_to_vec mkvecn
#define localreduction elllocalred
#define idmat matid
#define globalreduction ellglobalred
#define taniyama(e) elltaniyama((e),precdl)
#define chinois chinese
#define binome binomial
#define egalii equalii
#define gegal gequal
#define gegalgs gequalgs
#define gegalsg gequalsg
#define gzero gen_0
#define gun   gen_1
#define gdeux gen_2
#define realzero real_0
#define realzero_bit real_0_bit
#define realun real_1
#define realmun real_m1
#define gen2str GENtostr
#define gpui gpow
#define gpuigs gpowgs
#define classno3 hclassno
#define strtoGEN gp_read_str
#define flisexpr gp_read_str
#define flisseq gp_read_str
#define lisseq readseq
#define lisGEN gp_read_stream
#define lisexpr readseq
#define permute numtoperm
#define permuteInv permtonum
#define evallgef(x) 0
#define lgef lg
#define setlgef setlg
#define leadingcoeff(x) (pollead((x),-1))
#define poldivres poldivrem
#define nfdivres nfdivrem
#define gred gcopy
#define pvaluation Z_pvalrem
#define svaluation u_lvalrem
#define isprincipalrayall bnrisprincipal
#define rayclassno bnrclassno
#define rayclassnolist bnrclassnolist
#define idealhermite2 idealhnf0
#define gener_Fp pgener_Fp
#define gener_Fl pgener_Fl
#define cyclo polcyclo
#define tchebi polchebyshev1
#define legendre pollegendre
#define subcyclo polsubcyclo
#define leftright_pow gen_pow
#define leftright_pow_u gen_powu

#define apprgen padicappr
#define apprgen9 padicappr
#define factmod9 factorff
#define ggrandocp ggrando
#define glogagm glog
#define logagm  mplog
#define mpsqrtz  gopgz(absr,(x),(y))
#define adduumod Fl_add
#define subuumod Fl_sub
#define muluumod Fl_mul
#define divuumod Fl_div
#define powuumod Fl_powu
#define invumod Fl_inv
#define invsmod Fl_inv_signed
#define mpinvmod Fp_inv
#define powmodulo Fp_pow
#define mpsqrtmod Fp_sqrt
#define mpsqrtnmod Fp_sqrtn
#define mpsqrt  sqrtr
#define mpsqrtn  sqrtnr
#define resii  remii
#define resis  remis
#define ressi  remsi
#define resss  remss
#define resiiz  remiiz
#define resisz  remisz
#define ressiz  remsiz
#define resssz  remssz
#define gres    grem
#define lres    lrem
#define gdivise gdvd
#define divise dvdii
#define mpdivis dvdiiz
#define mpdivisis dvdisz
#define mpent mpfloor
#define mpentz mpfloorz
#define mpnegz(x,y) \
  STMT_START {pari_sp _av=avma;mpaff(mpneg(x),y);avma=_av;} STMT_END
#define mpabsz(x,y) \
  STMT_START {pari_sp _av=avma;mpaff(mpabs(x),y);avma=_av;} STMT_END
#define absrz(x,z)  mpabsz((x),(z))
#define negrz(x,z)  mpnegz((x),(z))

#define err pari_err
#define init pari_init

#define zero  (long long)gen_0
#define un    (long long)gen_1
#define deux  (long long)gen_2
#define lhalf (long long)ghalf

/* removed GEN subtypes */
#define t_FRACN  t_FRAC
#define t_RFRACN t_RFRAC
#define is_frac_t(t) ( (t) == t_FRAC )
#define is_rfrac_t(t) ( (t) == t_RFRAC )

/*casts*/
#define labsi   (long long)absi
#define labsr   (long long)absr
#define lach    (long long)gacosh
#define lacos   (long long)gacos
#define ladd    (long long)gadd
#define laddgs  (long long)gaddgs
#define laddii  (long long)addii
#define laddir  (long long)addir
#define laddis  (long long)addis
#define laddrr  (long long)addrr
#define laddsg  (long long)gaddsg
#define laddsi  (long long)addsi
#define laddrs  (long long)addrs
#define laddsr  (long long)addsr
#define ladj    (long long)adj
#define larg    (long long)garg
#define lash    (long long)gasinh
#define lasin   (long long)gasin
#define lassmat (long long)matcompanion
#define latan   (long long)gatan
#define lath    (long long)gatanh
#define lbezout (long long)bezout
#define lbinome (long long)binomial
#define lcaract (long long)caract
#define lcaradj (long long)caradj
#define lceil   (long long)gceil
#define lch     (long long)gcosh
#define lchangevar (long long)changevar
#define lclone  (long long)gclone
#define lconcat (long long)gconcat
#define lconj   (long long)gconj
#define lcontent (long long)content
#define lcopy   (long long)gcopy
#define lcos    (long long)gcos
#define lcvtoi  (long long)gcvtoi
#define lderiv  (long long)deriv
#define ldet2   (long long)det2
#define ldet    (long long)det
#define ldeuc   (long long)gdeuc
#define ldiscsr (long long)discsr
#define ldiventgs (long long)gdiventgs
#define ldiventsg (long long)gdiventsg
#define ldivgs  (long long)gdivgs
#define ldivii  (long long)divii
#define ldivir  (long long)divir
#define ldivis  (long long)divis
#define ldivmod (long long)gdivmod
#define ldivri  (long long)divri
#define ldivrr  (long long)divrr
#define ldivrs  (long long)divrs
#define ldivsg    (long long)gdivsg
#define ldivsi  (long long)divsi
#define ldivsr  (long long)divsr
#define ldvmdii (long long)dvmdii
#define ldvmdis (long long)dvmdis
#define ldvmdsi (long long)dvmdsi
#define lexp    (long long)gexp
#define lfibo   (long long)fibo
#define lfloor  (long long)gfloor
#define lfrac   (long long)gfrac
#define lgamd   (long long)ggammah
#define lgamma  (long long)ggamma
#define lgauss  (long long)gauss
#define lgcd    (long long)ggcd
#define lgetg   (long long)cgetg
#define lgeti   (long long)cgeti
#define lgetp   (long long)cgetp
#define lgetr   (long long)cgetr
#define licopy  (long long)icopy
#define limag   (long long)gimag
#define linteg  (long long)integ
#define linv    (long long)ginv
#define linvmat (long long)RgM_inv
#define linvmod (long long)ginvmod
#define llegendre (long long)legendre
#define llift   (long long)lift
#define llngamma  (long long)glngamma
#define llog    (long long)glog
#define lmaxgs    (long long)gmaxgs
#define lmax    (long long)gmax
#define lmaxsg    (long long)gmaxsg
#define lmings    (long long)gmings
#define lmin    (long long)gmin
#define lminsg    (long long)gminsg
#define lmodgs    (long long)gmodgs
#define lmodii  (long long)modii
#define lmod    (long long)gmod
#define lmodsg    (long long)gmodsg
#define lmodsi  (long long)modsi
#define lmodulcp  (long long)gmodulo
#define lmodulo   (long long)gmodulo
#define lmpabs  (long long)mpabs
#define lmpadd  (long long)mpadd
#define lmpcos  (long long)mpcos
#define lmpdiv  (long long)mpdiv
#define lmpent  (long long)mpent
#define lmpeuler (long long)mpeuler
#define lmpexp1 (long long)mpexpm1
#define lmpexp  (long long)mpexp
#define lmpfact (long long)mpfact
#define lmplog  (long long)mplog
#define lmpmul  (long long)mpmul
#define lmpneg  (long long)mpneg
#define lmppgcd (long long)mppgcd
#define lmppi   (long long)mppi
#define lmpshift (long long)mpshift
#define lmpsin  (long long)mpsin
#define lmpsqrt (long long)mpsqrt
#define lmpsub  (long long)mpsub
#define lmptrunc (long long)mptrunc
#define lmul2n  (long long)gmul2n
#define lmulgs  (long long)gmulgs
#define lmulii  (long long)mulii
#define lmulir  (long long)mulir
#define lmulis  (long long)mulis
#define lmul    (long long)gmul
#define lmulri  (long long)mulri
#define lmulrr  (long long)mulrr
#define lmulrs  (long long)mulrs
#define lmulsg  (long long)gmulsg
#define lmulsi  (long long)mulsi
#define lmulsr  (long long)mulsr
#define lmulss  (long long)mulss
#define lnegi   (long long)negi
#define lneg    (long long)gneg
#define lnegr   (long long)negr
#define lnorml2 (long long)gnorml2
#define lnorm   (long long)gnorm
#define lpile   (long long)gerepile
#define lpilecopy (long long)gerepilecopy
#define lpileupto (long long)gerepileupto
#define lpileuptoint (long long)gerepileuptoint
#define lpileuptoleaf (long long)gerepileuptoleaf
#define lpoleval (long long)poleval
#define lpowgs  (long long)gpowgs
#define lprec   (long long)gprec
#define lpsi    (long long)gpsi
#define lpuigs  (long long)gpuigs
#define lpui    (long long)gpui
#define lquadgen (long long)quadgen
#define lquadpoly (long long)quadpoly
#define lracine (long long)sqrtint
#define lrcopy  (long long)rcopy
#define lreal   (long long)greal
#define lrecip  (long long)recip
#define lred    (long long)gred
#define lremii  (long long)remii
#define lrem    (long long)grem
#define lrndtoi (long long)grndtoi
#define lroots  (long long)roots
#define lscalmat (long long)scalarmat
#define lscalsmat (long long)scalarmat_s
#define lsh     (long long)gsinh
#define lshifti (long long)shifti
#define lshift  (long long)gshift
#define lshiftr (long long)shiftr
#define lsin    (long long)gsin
#define lsqri   (long long)sqri
#define lsqr    (long long)gsqr
#define lsqrt   (long long)gsqrt
#define lstoi   (long long)stoi
#define lsub    (long long)gsub
#define lsubgs  (long long)gsubgs
#define lsubii  (long long)subii
#define lsubir  (long long)subir
#define lsubis  (long long)subis
#define lsubres (long long)resultant
#define lsubri  (long long)subri
#define lsubrr  (long long)subrr
#define lsubrs  (long long)subrs
#define lsubst  (long long)gsubst
#define lsubsg  (long long)gsubsg
#define lsubsi  (long long)subsi
#define lsubsr  (long long)subsr
#define ltan    (long long)gtan
#define ltchebi (long long)polchebyshev
#define lth     (long long)gtanh
#define ltrace  (long long)gtrace
#define ltrans  (long long)gtrans
#define ltrunc  (long long)gtrunc
#define lutoi   (long long)utoi
#define lround  (long long)ground
#define ldiv    (long long)gdiv
#endif
