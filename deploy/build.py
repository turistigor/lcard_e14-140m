import setuptools
import platform

cur_ptatform = ''
if platform.system() == 'Linux':
    cur_ptatform = 'linux_x86_64'
else:
    cur_ptatform = 'win_amd64'

def build(setup_kwargs):

    # Run targeted build separately as poetry does not support target builds yet
    try:
        setuptools.setup(
            **setup_kwargs, 
            options = { 
                'bdist_wheel': { 'plat_name': cur_ptatform },
            }
        )
    except:
        print("Failed to create targeted wheel")