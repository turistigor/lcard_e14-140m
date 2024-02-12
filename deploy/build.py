import setuptools, os

def build(setup_kwargs):
    try:
        setuptools.setup(
            **setup_kwargs, 
            options = { 
                'bdist_wheel': { 'plat_name': os.getenv('PP_PYTHON_TARGET', 'any') },
            }
        )
    except:
        print("Failed to create targeted wheel")