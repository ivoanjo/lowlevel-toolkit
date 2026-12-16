#include <ruby/ruby.h>

static VALUE noop_fiber_body(
  RB_UNUSED_VAR(VALUE yielded_arg),
  RB_UNUSED_VAR(VALUE callback_arg),
  RB_UNUSED_VAR(int argc),
  RB_UNUSED_VAR(const VALUE *argv),
  RB_UNUSED_VAR(VALUE blockarg)
) {
  return Qnil;
}

static VALUE fiber_self_test_in_thread(RB_UNUSED_VAR(void *unused)) {
  rb_fiber_resume(rb_fiber_new(noop_fiber_body, Qnil), 0, NULL);
  rb_fiber_current();
  return Qnil;
}

static VALUE fiber_self_test(RB_UNUSED_VAR(VALUE _)) {
  rb_funcall(rb_thread_create(fiber_self_test_in_thread, NULL), rb_intern("value"), 0);
  return Qnil;
}

void init_fiber_self_test(VALUE lowlevel_toolkit_module) {
  rb_define_singleton_method(lowlevel_toolkit_module, "fiber_self_test", fiber_self_test, 0);
}
