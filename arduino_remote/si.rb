require 'sinatra'

state = 0;

get '/hi' do
  "Hello World!"
end

get '/on' do
  state = 1;
end

get '/off' do
  state = 2;
end

get '/' do
  if state == 1
    File.read(File.join('index-on.html'))
  else
    File.read(File.join('index-off.html'))
  end
end