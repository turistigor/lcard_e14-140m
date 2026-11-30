import setuptools, platform

'''
"setuptools" uses the default data, 
the values from this script are not applied and are here as a sample, 
for possible further refinement
'''
def build(setup_kwargs):
    try:
        setuptools.setup(
            **setup_kwargs, 
            options = { 
                'bdist_wheel': { 'plat_name': platform.system() },
            }
        )
    except:
        print("Failed to create targeted wheel")