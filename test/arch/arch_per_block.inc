code:yyskip = topindent (.api.generic ? YYSKIP (.api_style.functions ? "();") : YYCURSOR " += 1;") " /* default */" nl;
code_x86:yyskip = topindent (.api.generic ? YYSKIP (.api_style.functions ? "();") : YYCURSOR " += 1;") " /* x86 */" nl;
code:yypeek = topindent yych " = " (.api.generic ? YYPEEK (.api_style.functions ? "()") : "*" YYCURSOR) "; /* fallback */" nl;
code_x86:yyrestore = <undefined>;
