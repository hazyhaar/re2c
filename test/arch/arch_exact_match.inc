code_x86:yyskip = topindent (.api.generic ? YYSKIP (.api_style.functions ? "();") : YYCURSOR " += 1;") " /* x86 */" nl;
code:yyskip = topindent (.api.generic ? YYSKIP (.api_style.functions ? "();") : YYCURSOR " += 1;") " /* generic */" nl;
