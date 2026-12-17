#include <ruby/ruby.h>

static VALUE noop_fiber_body(VALUE yielded_arg, VALUE callback_arg, int argc, const VALUE *argv, VALUE blockarg) {
  return Qnil;
}

static VALUE fiber_self_test(VALUE _) {
  rb_fiber_resume(rb_fiber_new(noop_fiber_body, Qnil), 0, NULL);
  return Qnil;
}

void init_fiber_self_test(VALUE lowlevel_toolkit_module) {
  rb_define_singleton_method(lowlevel_toolkit_module, "fiber_self_test", fiber_self_test, 0);
}
