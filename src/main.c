#include "renderer.h"
#include "scene.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <SCENE_PATH> [CONFIG_PATH]", argv[0]);
        exit(1);
    }

    // tmp seed
    srand(123456789);
    RenderConfig rc = init_config(argc > 2 ? argv[2] : NULL);
    struct Scene s = load_scene_file(argv[1]);
    struct Image img;

#ifdef DEBUG
    img = render_raycast(&s, &rc);
    save_img_ascii(&img, "./render_preview.ppm");
    free_image(&img);
#endif

    img = render_path_trace(&s, &rc);
    save_img_ascii(&img, "./render.ppm");
    free_image(&img);

    free_scene(&s);
    return 0;
}
