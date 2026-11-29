HYPOTHESIS = ('RegistrationInterface::Unknown_5FA0B0 (N4): the scratch-register rotation in the +0x2CC copy / EB compare '
              'shifts by one with one more named temp before it (inbody1 shows it): natural named locals (the find result, '
              'the payment name, the trial test) and a dead EB local')
FILE = 'app/client/ui_registration.cpp'
SYMBOL = ''
ADDRESS = 0x5FA0B0
T2 = '\t\t'
T4 = '\t\t\t\t'
T5 = '\t\t\t\t\t'
FOUND = T2 + 'bool found = false;\n'
NAME = T4 + 'if (PaymentTypeNames[*type]) {\n'
FIND = T5 + 'if (std::find(Unknown598.begin(), Unknown598.end(), *type) == Unknown598.end()) {\n'
TRIAL = T2 + 'if ((*it).Unknown10 == ProductTrial && (!Unknown1CF || Unknown11D)) {\n'
FORMS = {
    'dead_eb': [(FOUND, T2 + 'const char *eb = ProductEB; bool found = false;\n')],
    'find_local': [(FIND, T5 + 'std::vector<int>::iterator f = std::find(Unknown598.begin(), Unknown598.end(), *type); if (f == Unknown598.end()) {\n')],
    'name_local': [(NAME, T4 + 'const char *name = PaymentTypeNames[*type]; if (name) {\n')],
    'trial_bool': [(TRIAL, T2 + 'bool trial = (*it).Unknown10 == ProductTrial; if (trial && (!Unknown1CF || Unknown11D)) {\n')],
    'find_name': [(FIND, T5 + 'std::vector<int>::iterator f = std::find(Unknown598.begin(), Unknown598.end(), *type); if (f == Unknown598.end()) {\n'),
                  (NAME, T4 + 'const char *name = PaymentTypeNames[*type]; if (name) {\n')],
    'find_end_local': [(FIND, T5 + 'std::vector<int>::iterator end = Unknown598.end(); if (std::find(Unknown598.begin(), end, *type) == end) {\n')],
    'int_t_ref_find': [(FIND, T5 + 'const int &t = *type; if (std::find(Unknown598.begin(), Unknown598.end(), t) == Unknown598.end()) {\n')],
}
