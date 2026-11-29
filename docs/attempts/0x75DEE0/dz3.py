HYPOTHESIS = 'dz3: with dist2 initialised, is the D272 if(0) Destroy_Iterator device still needed'
FILE = 'app/client/enbdazzle.cpp'
SYMBOL = 'MainViewDazzleHandlerClass::Compute_Dazzle_Visibility'
ADDRESS = 0x75DEE0

FORMS = {
    'no_device': [('\tif (0) { scene->Destroy_Iterator(NULL); }', '\t')],
}
