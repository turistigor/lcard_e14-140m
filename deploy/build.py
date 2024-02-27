import setuptools

def build(setup_kwargs):
    try:
        setuptools.setup(
            **setup_kwargs, 
            options = { 
                'bdist_wheel': { 'plat_name': 'any' },
            }
        )
    except:
        print("Failed to create targeted wheel")