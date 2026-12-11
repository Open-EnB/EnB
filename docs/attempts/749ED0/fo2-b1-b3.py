HYPOTHESIS = ('FO2 batch 1 on 0x749ED0: claim428 measured the W/A tail-merge cost stopping at 20 (needs > 20), its 11-cost '
              'displacement term set by a sequential definition index; declaration order of the locals (flags, options, '
              'buffer, channel) moves that index without code')
FILE = 'app/client/sclient.cpp'
SYMBOL = ''
ADDRESS = 0x749ED0

TOP = ('\tOptionManagerClass *options = OptionManagerClass::Instance;\n'
       '\tstd::string channel = "";\n'
       '\tbool valid = true;\n'
       '\tbool monitoring = true;\n')
O = '\tOptionManagerClass *options = OptionManagerClass::Instance;\n'
C = '\tstd::string channel = "";\n'
V = '\tbool valid = true;\n'
M = '\tbool monitoring = true;\n'
BUF = '\tchar buffer[512];\n\tSafe_Strncpy(buffer, 512, text);\n'

FORMS = {
    'flags_first': [(TOP, V + M + O + C)],
    'flags_mid': [(TOP, O + V + M + C)],
    'chan_first': [(TOP, C + O + V + M)],
    'mon_first': [(TOP, M + O + C + V)],
    'buf_top': [(TOP, '\tchar buffer[512];\n' + O + C + V + M[:-1]), (BUF, '\tSafe_Strncpy(buffer, 512, text);\n\n')],
    'buf_top2': [(TOP, O + '\tchar buffer[512];\n' + C + V + M[:-1]), (BUF, '\tSafe_Strncpy(buffer, 512, text);\n\n')],
    'flags_decl_late': [(TOP, O + C + '\tbool valid = true, monitoring = true;\n\n')],
    'valid_after': [(TOP, O + C + M + V)],
}
HYPOTHESIS = ('FO2 batch 2 on 0x749ED0: the char buffer declared before / after channel at the top (a C-style top-of-block '
              'declaration) moves the definition index of channel that claim428 found in the W/A merge cost')
FILE = 'app/client/sclient.cpp'
SYMBOL = ''
ADDRESS = 0x749ED0

TOP = ('\tOptionManagerClass *options = OptionManagerClass::Instance;\n'
       '\tstd::string channel = "";\n'
       '\tbool valid = true;\n'
       '\tbool monitoring = true;\n')
O = '\tOptionManagerClass *options = OptionManagerClass::Instance;\n'
C = '\tstd::string channel = "";\n'
V = '\tbool valid = true;\n'
M = '\tbool monitoring = true;\n'
B = '\tchar buffer[512];'
BUF = ('\tchar buffer[512];\n\tSafe_Strncpy(buffer, 512, text);\n\tstd::vector<std::string> words;\n'
       '\tUnknown_740050(buffer, " ", 2, words);\n')
BUF2 = ('\n\tSafe_Strncpy(buffer, 512, text);\n\tstd::vector<std::string> words;\n'
        '\tUnknown_740050(buffer, " ", 2, words);\n')

FORMS = {
    'buf_first': [(TOP, B + O + C + V + M), (BUF, BUF2)],
    'buf_after_opt': [(TOP, O + B + C + V + M), (BUF, BUF2)],
    'buf_after_chan': [(TOP, O + C + B + V + M), (BUF, BUF2)],
    'buf_last': [(TOP, O + C + V + M[:-1] + B + '\n'), (BUF, BUF2)],
}
HYPOTHESIS = ('FO2 batch 3 on 0x749ED0: the send part as nested if / else with one return(true) at the end (W and M fall '
              'through scope ends instead of returning), so W\'s ~channel reaches the shared end through the block exit')
FILE = 'app/client/sclient.cpp'
SYMBOL = ''
ADDRESS = 0x749ED0

OLD = ('\tif (words.size() != 2) {\n'
       '\t\tUnknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);\n'
       '\t\treturn(true);\n'
       '\t}\n'
       '\tstd::string message = Unknown_73FEF0(words[1].c_str());\n'
       '\tif (message.length() == 0) {\n'
       '\t\tUnknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);\n'
       '\t\treturn(true);\n'
       '\t}\n'
       '\tClientChatRequestPacketClass packet(0, Get_Player_ID());	// NAME 2 builder\n'
       '\tpacket.Unknown24 = channel;\n'
       '\tpacket.Unknown34 = message;\n'
       '\tSend_Packet(&packet);\n'
       '\treturn(true);\n'
       '}\n')

S1 = ('\tif (words.size() != 2) {\n'
      '\t\tUnknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);\n'
      '\t} else {\n'
      '\t\tstd::string message = Unknown_73FEF0(words[1].c_str());\n'
      '\t\tif (message.length() == 0) {\n'
      '\t\t\tUnknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);\n'
      '\t\t} else {\n'
      '\t\t\tClientChatRequestPacketClass packet(0, Get_Player_ID());	// NAME 2 builder\n'
      '\t\t\tpacket.Unknown24 = channel;\n'
      '\t\t\tpacket.Unknown34 = message;\n'
      '\t\t\tSend_Packet(&packet);\n'
      '\t\t}\n'
      '\t}\n'
      '\treturn(true);\n'
      '}\n')

# W returns, M falls through
S2 = ('\tif (words.size() != 2) {\n'
      '\t\tUnknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);\n'
      '\t\treturn(true);\n'
      '\t}\n'
      '\tstd::string message = Unknown_73FEF0(words[1].c_str());\n'
      '\tif (message.length() == 0) {\n'
      '\t\tUnknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);\n'
      '\t} else {\n'
      '\t\tClientChatRequestPacketClass packet(0, Get_Player_ID());	// NAME 2 builder\n'
      '\t\tpacket.Unknown24 = channel;\n'
      '\t\tpacket.Unknown34 = message;\n'
      '\t\tSend_Packet(&packet);\n'
      '\t}\n'
      '\treturn(true);\n'
      '}\n')

# positive tests: send inside, messages after
S3 = ('\tif (words.size() == 2) {\n'
      '\t\tstd::string message = Unknown_73FEF0(words[1].c_str());\n'
      '\t\tif (message.length() != 0) {\n'
      '\t\t\tClientChatRequestPacketClass packet(0, Get_Player_ID());	// NAME 2 builder\n'
      '\t\t\tpacket.Unknown24 = channel;\n'
      '\t\t\tpacket.Unknown34 = message;\n'
      '\t\t\tSend_Packet(&packet);\n'
      '\t\t\treturn(true);\n'
      '\t\t}\n'
      '\t\tUnknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);\n'
      '\t\treturn(true);\n'
      '\t}\n'
      '\tUnknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);\n'
      '\treturn(true);\n'
      '}\n')

# W in an else at the end
S4 = ('\tif (words.size() == 2) {\n'
      '\t\tstd::string message = Unknown_73FEF0(words[1].c_str());\n'
      '\t\tif (message.length() == 0) {\n'
      '\t\t\tUnknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);\n'
      '\t\t\treturn(true);\n'
      '\t\t}\n'
      '\t\tClientChatRequestPacketClass packet(0, Get_Player_ID());	// NAME 2 builder\n'
      '\t\tpacket.Unknown24 = channel;\n'
      '\t\tpacket.Unknown34 = message;\n'
      '\t\tSend_Packet(&packet);\n'
      '\t} else {\n'
      '\t\tUnknown_74D990(CHAT_TYPE_ERROR_CONTEXT, "No message to send.", 0);\n'
      '\t}\n'
      '\treturn(true);\n'
      '}\n')

def pad(s):
    return s + '\n' * (OLD.count('\n') - s.count('\n'))

FORMS = {
    'nested_all': [(OLD, pad(S1))],
    'm_falls': [(OLD, pad(S2))],
    'positive': [(OLD, pad(S3))],
    'w_else': [(OLD, pad(S4))],
}
