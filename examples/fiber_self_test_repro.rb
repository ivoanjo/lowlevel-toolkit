$stdout.sync = true
mode = ARGV[0] || "1"
max = (ARGV[1] || "5000").to_i
require "lowlevel-toolkit"
GC.stress = (mode == "true" ? true : mode.to_i)
puts "RUBY: #{RUBY_DESCRIPTION} | GC.stress=#{GC.stress.inspect}"
t0 = Process.clock_gettime(Process::CLOCK_MONOTONIC)
n = 0
while n < max
  LowlevelToolkit.fiber_self_test
  n += 1
  if (n % 100) == 0
    puts "#{n} self-tests, #{(Process.clock_gettime(Process::CLOCK_MONOTONIC) - t0).round(1)}s"
  end
end
puts "SURVIVED #{n} self-tests under GC.stress=#{mode}"
