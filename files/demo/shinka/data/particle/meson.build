subdir('shinka_demo_particle')

shinka_demo_particle_narc = custom_target(
    'shinka_demo_particle.narc',
    input : [
        shinka_demo_spa_files,
    ],
    command : [
        nitroarc_exe,
        '--create',
        '--index',
        '--file', '@OUTPUT0@',
        '@PRIVATE_DIR@',
    ],
    output : [
        'shinka_demo_particle.narc',
        'shinka_demo_particle.naix'
    ]
)

nitrofs_files += shinka_demo_particle_narc
naix_headers += shinka_demo_particle_narc[1]
