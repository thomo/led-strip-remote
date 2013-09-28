require 'sinatra'
require 'pp'

state = 0;

get '/config' do
  File.read(File.join('config.html'))
end

get '/' do
  if state == 1
    File.read(File.join('index-on.html'))
  else
    File.read(File.join('index-off.html'))
  end
end

post '/mode' do
  pp "#{params}"
  if params[:state] == "off" 
    state = 0
  else 
    state = 1
  end
  
  pp state
  redirect "/", 303
end

post '/config' do
  pp "#{params}"
  "Set new value #{params}"
end