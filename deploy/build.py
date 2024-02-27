import setuptools, platform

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