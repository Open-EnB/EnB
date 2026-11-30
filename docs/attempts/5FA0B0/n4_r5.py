HYPOTHESIS = ('RegistrationInterface::Unknown_5FA0B0 (N4): the block-scoped this-pointer local (0x6AAD10\'s lever) at the '
              'nested blocks of the loop: the EB block, the for body, the find block, the type 3 block')
FILE = 'app/client/ui_registration.cpp'
SYMBOL = ''
ADDRESS = 0x5FA0B0
EBB = '\t\tif ((*it).Unknown10 == ProductEB) {\n'
FORB = '\t\t\tfor (std::vector<int>::iterator type = (*it).Unknown4C.begin(); type != (*it).Unknown4C.end(); type++) {\n'
NAME = '\t\t\t\tif (PaymentTypeNames[*type]) {\n'
FIND = '\t\t\t\t\tif (std::find(Unknown598.begin(), Unknown598.end(), *type) == Unknown598.end()) {\n'
T3 = '\t\t\t\t\t\tif (*type == 3) {\n'
CPY = '\t\t\t\t\t\t\tUnknown2CC = *it;\n'
PB = '\t\t\t\t\t\tUnknown598.push_back(*type);\n'
S = ' RegistrationInterface *self = this;\n'
SC = (CPY, '\t\t\t\t\t\t\tself->Unknown2CC = *it;\n')
SP = (PB, '\t\t\t\t\t\tself->Unknown598.push_back(*type);\n')
SF = (FIND, '\t\t\t\t\tif (std::find(self->Unknown598.begin(), self->Unknown598.end(), *type) == self->Unknown598.end()) {\n')
FORMS = {
    't3_cpy': [(T3, T3[:-1] + S), SC],
    'find_cpy': [(FIND, FIND[:-1] + S), SC],
    'find_cpy_pb': [(FIND, FIND[:-1] + S), SC, SP],
    'name_all': [(NAME, NAME[:-1] + S), SF, SC, SP],
    'for_all': [(FORB, FORB[:-1] + S), SF, SC, SP],
    'eb_all': [(EBB, EBB[:-1] + S), SF, SC, SP],
    'eb_cpy': [(EBB, EBB[:-1] + S), SC],
    'name_cpy': [(NAME, NAME[:-1] + S), SC],
}
