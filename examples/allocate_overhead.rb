require "benchmark/ips"
require "lowlevel-toolkit"

def run_benchmark(config_name)
  Benchmark.ips do |x|
    x.config(time: 20, warmup: 2)

    x.report("#{RUBY_VERSION} #{config_name}", "Object.allocate")
    x.save! "allocate_overhead-results.json"
    x.compare!
  end
end

run_benchmark(ENV['CONFIG'] || '')
