import itertools
HYPOTHESIS='save side: VIDTEST split as file statics; end-of-function spellings decide the inline budget'
FILE='app/shared/spln_db.cpp'
SYMBOL='SplineDatabaseClass::Save_Chunks'
ADDRESS=0x487B20
KEND_OLD="""			return false;
		}
	}
	if (csave.End_Chunk()) {
		return true;
	}
	return false;
}

// @0x487F00"""
SEND_OLD="""	if (csave.End_Chunk()) {
		return true;
	}
	return false;
}

// @0x4881F0"""
ENDS={'t':"	if (csave.End_Chunk()) {\n		return true;\n	}\n	return false;\n}",
 'f':"	if (!csave.End_Chunk()) {\n		return false;\n	}\n	return true;\n}",
 'q':"	return csave.End_Chunk() ? true : false;\n}",
 'r':"	return csave.End_Chunk();\n}"}
BOLD="""	if (!csave.Write(&entry->BetaKey, 4)) {
		return false;
	}
	return true;
}"""
BEND={'f':BOLD,'t':"	if (csave.Write(&entry->BetaKey, 4)) {\n		return true;\n	}\n	return false;\n}",'n':"	return csave.Write(&entry->BetaKey, 4) != 0;\n}"}
WOLD="""	unsigned int length = 0;
	if (string != NULL && strlen(string) != 0) {
		length = strlen(string) + 1;
		if (csave.Write(&length, 4) < 4) {
			return false;
		}
		if (csave.Write(string, length) >= length) {
			return true;
		}
		return false;
	}
	if (csave.Write(&length, 4) >= 4) {
		return true;
	}
	return false;
}"""
WF="""	unsigned int length = 0;
	if (string != NULL && strlen(string) != 0) {
		length = strlen(string) + 1;
		if (csave.Write(&length, 4) < 4) {
			return false;
		}
		if (csave.Write(string, length) < length) {
			return false;
		}
	} else {
		if (csave.Write(&length, 4) < 4) {
			return false;
		}
	}
	return true;
}"""
WG=WF.replace("		}\n	} else {\n		if (csave.Write(&length, 4) < 4) {\n			return false;\n		}\n	}\n	return true;","		}\n		return true;\n	}\n	if (csave.Write(&length, 4) < 4) {\n		return false;\n	}\n	return true;")
WN=WOLD.replace("		if (csave.Write(string, length) >= length) {\n			return true;\n		}\n		return false;","		return csave.Write(string, length) >= length;").replace("	if (csave.Write(&length, 4) >= 4) {\n		return true;\n	}\n	return false;","	return csave.Write(&length, 4) >= 4;")
W={'o':WOLD,'F':WF,'G':WG,'N':WN}
assert WG!=WF and WN!=WOLD
FORMS={}
def form(k,s,b,w):
    pad=lambda o,n: n+'\n'*0
    h=[]
    if k!='t': h.append((KEND_OLD,KEND_OLD.replace(ENDS['t'],ENDS[k])))
    if s!='t': h.append((SEND_OLD,SEND_OLD.replace(ENDS['t'],ENDS[s])))
    if b!='f': h.append((BOLD,BEND[b]))
    if w!='o': h.append((WOLD,W[w]))
    return h
# the line count differs between spellings: no assert sits between these functions and the pad, so it is restored on landing
for k,s,b,w in itertools.product('tf','tf','fn','oFGN'):
    f=form(k,s,b,w)
    if f: FORMS[k+s+b+w]=f
for x in ('qqfo','qqfF','qqnN'): FORMS[x]=form(*x)
