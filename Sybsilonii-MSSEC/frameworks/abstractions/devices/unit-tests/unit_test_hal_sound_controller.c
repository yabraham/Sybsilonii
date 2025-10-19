#include <unit-test.h>
#include <devices/sound_controller.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	sound_controller_t *const sound_controller =
		new (__class_SoundController, &unit_test_malloc, "user_sound_controller", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "sound_controller type is \"%s\" (@%p).\n",
		sound_controller_name(sound_controller_type_of(sound_controller)),
		(void*)sound_controller_type_of(sound_controller));
	fprintf(stderr, "sound_controller name is \"%s\".\n", sound_controller_name(sound_controller));
	fprintf(stderr, "sound_controller refcounter is \"%lu\".\n",
		reference_counter_value(sound_controller_refcounter(sound_controller)));
	fprintf(stderr, "sound_controller parent is %p (\"%s\").\n",
		(void*)sound_controller_parent(sound_controller),
		sound_controller_parent(sound_controller) ? object_name(sound_controller_parent(sound_controller)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(sound_controller);

	return EXIT_SUCCESS;
}
