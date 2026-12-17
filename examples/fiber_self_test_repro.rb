puts RUBY_DESCRIPTION

require "lowlevel-toolkit"

GC.stress = 1
5000.times { Thread.new { LowlevelToolkit.fiber_self_test }.value }
