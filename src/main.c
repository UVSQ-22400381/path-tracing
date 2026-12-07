#include "renderer.h"
#include "scene.h"
#include "config.h"
#include <stdio.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <scene_path>", argv[0]);
        exit(1);
    }

    RenderConfig rc = init_config();
    struct Scene s = load_scene_file(argv[1]);
    struct Image img;

    img = render_raycast(&s, &rc);
    save_img_ascii(&img, "./render_preview.ppm");
    free_image(&img);

    img = render_path_trace(&s, &rc);
    save_img_ascii(&img, "./render.ppm");
    free_image(&img);

    free_scene(&s);
    return 0;
}
